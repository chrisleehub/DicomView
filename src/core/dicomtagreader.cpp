#include "dicomtagreader.h"

#include "logging.h"
#include "dicomsequenceattribute.h"
#include "dicomattribute.h"
#include "dicomvalueattribute.h"
#include "dicomsequenceitem.h"

#include <QStringList>
#include <QTextCodec>

#include <dcfilefo.h>
#include <dcdeftag.h>
#include <dcmetinf.h>

namespace {


bool isEncodedText(const DcmTag &tag)
{
    DcmEVR vr = tag.getVR().getEVR();

    switch (vr)
    {
        case EVR_SH:
        case EVR_LO:
        case EVR_ST:
        case EVR_PN:
        case EVR_LT:
        case EVR_UT:
            return true;
        default:
            return false;
    }
}

}

namespace dview {

DICOMTagReader::DICOMTagReader()
{
    initialize();
}

DICOMTagReader::DICOMTagReader(const QString &filename, DcmDataset *dcmDataset)
{
    initialize();
    this->setDcmDataset(filename, dcmDataset);
}

DICOMTagReader::DICOMTagReader(const QString &filename)
{
    initialize();
    this->setFile(filename);
}

DICOMTagReader::~DICOMTagReader()
{
    deleteDataLastLoadedFile();
}

void DICOMTagReader::deleteDataLastLoadedFile()
{
    if (m_dicomData)
    {
        delete m_dicomData;
        m_dicomData = NULL;
    }
    if (m_dicomHeader)
    {
        delete m_dicomHeader;
        m_dicomHeader = NULL;
    }

    
    foreach (const DICOMTag &tag, m_sequencesCache.keys())
    {
        delete m_sequencesCache.take(tag);
    }
}

bool DICOMTagReader::setFile(const QString &filename)
{
    DcmFileFormat dicomFile;

    m_filename = filename;

    OFCondition status = dicomFile.loadFile(qPrintable(filename));
    if (status.good())
    {
        m_hasValidFile = true;
        
        deleteDataLastLoadedFile();

        m_dicomHeader = new DcmMetaInfo(*dicomFile.getMetaInfo());
        m_dicomData = dicomFile.getAndRemoveDataset();
        initializeTextCodec();
    }
    else
    {
        m_hasValidFile = false;
        DEBUG_LOG(QString("Error en llegir l'arxiu [%1]\nPossible causa: %2 ").arg(filename).arg(status.text()));
        ERROR_LOG(QString("Error en llegir l'arxiu [%1]\nPossible causa: %2 ").arg(filename).arg(status.text()));
        return false;
    }

    return true;
}

bool DICOMTagReader::canReadFile() const
{
    return m_hasValidFile;
}

QString DICOMTagReader::getFileName() const
{
    return m_filename;
}

void DICOMTagReader::setDcmDataset(const QString &filename, DcmDataset *dcmDataset)
{
    if (!dcmDataset)
    {
        return;
    }

    m_filename = filename;
    
    
    
    
    m_hasValidFile = true;

    deleteDataLastLoadedFile();

    m_dicomData = dcmDataset;
    initializeTextCodec();
}

DcmDataset* DICOMTagReader::getDcmDataset() const
{
    return m_dicomData;
}

bool DICOMTagReader::tagExists(const DICOMTag &tag) const
{
    if (!m_dicomData && !m_dicomHeader)
    {
        DEBUG_LOG("No dataset nor header is loaded.");
        return false;
    }

    bool existsInDataset = m_dicomData && m_dicomData->tagExists(DcmTagKey(tag.getGroup(), tag.getElement()));
    bool existsInHeader = m_dicomHeader && m_dicomHeader->tagExists(DcmTagKey(tag.getGroup(), tag.getElement()));

    return existsInDataset || existsInHeader;
}

bool DICOMTagReader::hasAttribute(const DICOMTag &tag) const
{
    return tagExists(tag);
}

QString DICOMTagReader::getValueAttributeAsQString(const DICOMTag &tag) const
{
    if (!m_dicomData && !m_dicomHeader)
    {
        DEBUG_LOG("No dataset nor header is loaded. Returning default QString.");
        return QString();
    }

    
    DcmItem *dcmItems[2] = { m_dicomData, m_dicomHeader };
    QString result;

    for (int i = 0; i < 2; i++)
    {
        if (dcmItems[i])
        {
            OFString value;
            OFCondition status = dcmItems[i]->findAndGetOFStringArray(DcmTagKey(tag.getGroup(), tag.getElement()), value);

            if (status.good())
            {
                if (m_textCodec && isEncodedText(DcmTag(tag.getGroup(), tag.getElement())))
                {
                    result = m_textCodec->toUnicode(value.c_str());
                }
                else
                {
                    result = value.c_str();
                }
                break;
            }
            else
            {
                logStatusForTagOperation(tag, status);
            }
        }
    }

    return result;
}

QByteArray DICOMTagReader::getValueAttributeAsByteArray(const DICOMTag &tag) const
{
    if (!m_dicomData && !m_dicomHeader)
    {
        DEBUG_LOG("No dataset nor header is loaded. Returning default QByteArray.");
        return QByteArray();
    }

    
    DcmItem *dcmItems[2] = { m_dicomData, m_dicomHeader };
    QByteArray result;

    for (int i = 0; i < 2; i++)
    {
        if (dcmItems[i])
        {
            const Uint8 *value;
            unsigned long size;
            OFCondition status = dcmItems[i]->findAndGetUint8Array(DcmTagKey(tag.getGroup(), tag.getElement()), value, &size);

            if (status.good())
            {
                result = QByteArray(reinterpret_cast<const char*>(value), size);
                break;
            }
            else
            {
                logStatusForTagOperation(tag, status);
            }
        }
    }

    return result;
}

DICOMValueAttribute* DICOMTagReader::getValueAttribute(const DICOMTag &attributeTag) const
{
    if (!m_dicomData && !m_dicomHeader)
    {
        DEBUG_LOG("No dataset nor header is loaded. Returning null.");
        return 0;
    }

    
    DcmItem *dcmItems[2] = { m_dicomData, m_dicomHeader };
    DICOMValueAttribute *valueAttribute = 0;

    for (int i = 0; i < 2; i++)
    {
        if (dcmItems[i])
        {
            DcmElement *dicomElement = NULL;
            OFCondition status = m_dicomData->findAndGetElement(DcmTagKey(attributeTag.getGroup(), attributeTag.getElement()), dicomElement);

            if (status.good())
            {
                valueAttribute = convertToDICOMValueAttribute(dicomElement, DICOMTagReader::AllTags);
                break;
            }
            else
            {
                logStatusForTagOperation(attributeTag, status);
            }
        }
    }

    return valueAttribute;
}

DICOMSequenceAttribute* DICOMTagReader::getSequenceAttribute(const DICOMTag &sequenceTag, DICOMTagReader::ReturnValueOfTags returnValueOfTags) const
{
    if (!m_dicomData)
    {
        DEBUG_LOG("No m_dicomData (DcmDataset). Returning null.");
        return NULL;
    }

    
    if (m_sequencesCache.contains(sequenceTag))
    {
        return m_sequencesCache[sequenceTag];
    }

    
    DcmSequenceOfItems *sequence = NULL;
    OFCondition status = m_dicomData->findAndGetSequence(DcmTagKey(sequenceTag.getGroup(), sequenceTag.getElement()), sequence, OFTrue);

    if (status.good())
    {
        DEBUG_LOG(QString("Sequence %1 found").arg(sequenceTag.getKeyAsQString()));
        m_sequencesCache[sequenceTag] = convertToDICOMSequenceAttribute(sequence, returnValueOfTags);
        return m_sequencesCache[sequenceTag];
    }
    else
    {
        logStatusForTagOperation(sequenceTag, status);
        m_sequencesCache[sequenceTag] = NULL;
        return NULL;
    }
}

DICOMSequenceItem* DICOMTagReader::getFirstSequenceItem(const DICOMTag &sequenceTag, ReturnValueOfTags returnValueOfTags) const
{
    DICOMSequenceAttribute *sequence = getSequenceAttribute(sequenceTag, returnValueOfTags);

    if (sequence)
    {
        const QList<DICOMSequenceItem*> &items = sequence->getItems();

        if (!items.isEmpty())
        {
            return items.first();
        }
    }

    return nullptr;
}

void DICOMTagReader::initialize()
{
    m_dicomData = 0;
    m_dicomHeader = 0;
    m_hasValidFile = false;
    m_textCodec = 0;
}

void DICOMTagReader::initializeTextCodec()
{
    if (tagExists(DICOMSpecificCharacterSet))
    {
        QString encoding = getValueAttributeAsQString(DICOMSpecificCharacterSet);
        m_textCodec = QTextCodec::codecForName(encoding.toLatin1());
    }
    else
    {
        
        m_textCodec = QTextCodec::codecForName("ISO 8859-1");
    }
}

DICOMSequenceAttribute* DICOMTagReader::convertToDICOMSequenceAttribute(DcmSequenceOfItems *dcmtkSequence,
                                                                        DICOMTagReader::ReturnValueOfTags returnValueOfTags) const
{
    if (!dcmtkSequence)
    {
        return 0;
    }
    
    DICOMSequenceAttribute *sequenceAttribute = new DICOMSequenceAttribute();

    sequenceAttribute->setTag(DICOMTag(dcmtkSequence->getGTag(), dcmtkSequence->getETag()));

    for (unsigned int i = 0; i < dcmtkSequence->card(); i++)
    {
        DICOMSequenceItem *dicomItem = new DICOMSequenceItem();
        DcmItem *dcmtkItem = dcmtkSequence->getItem(i);
        for (unsigned int j = 0; j < dcmtkItem->card(); j++)
        {
            DcmElement *element = dcmtkItem->getElement(j);
            
            if (!element->isLeaf())
            {
                dicomItem->addAttribute(convertToDICOMSequenceAttribute(OFstatic_cast(DcmSequenceOfItems*, element), returnValueOfTags));
            }
            else
            {
                DICOMValueAttribute *dicomValueAttribute = convertToDICOMValueAttribute(element, returnValueOfTags);

                if (dicomValueAttribute != NULL)
                {
                    dicomItem->addAttribute(dicomValueAttribute);
                }
            }
        }
        sequenceAttribute->addItem(dicomItem);
    }

    return sequenceAttribute;
}

DICOMValueAttribute* DICOMTagReader::convertToDICOMValueAttribute(DcmElement *dcmtkDICOMElement, DICOMTagReader::ReturnValueOfTags returnValueOfTags) const
{
    if (!dcmtkDICOMElement)
    {
        return 0;
    }
    
    if (!dcmtkDICOMElement->isLeaf())
    {
        
        return 0;
    }
    
    DICOMValueAttribute *dicomValueAttribute = new DICOMValueAttribute();
    dicomValueAttribute->setTag(DICOMTag(dcmtkDICOMElement->getGTag(), dcmtkDICOMElement->getETag()));

    if (returnValueOfTags != DICOMTagReader::ExcludeHeavyTags ||
        (dcmtkDICOMElement->getTag() != DcmTag(DCM_PixelData) && dcmtkDICOMElement->getTag() != DcmTag(DCM_OverlayData)))
    {
        OFString value;
        OFCondition status = dcmtkDICOMElement->getOFStringArray(value);

        if (status.good())
        {
            QString string;

            if (m_textCodec && isEncodedText(dcmtkDICOMElement->getTag()))
            {
                string = m_textCodec->toUnicode(value.c_str());
            }
            else
            {
                string = value.c_str();
            }

            dicomValueAttribute->setValue(string);

            
            if (dcmtkDICOMElement->getVR() == EVR_UN)
            {
                dicomValueAttribute->setValueRepresentation(DICOMValueAttribute::Unknown);
            }
        }
        else
        {
            dicomValueAttribute->setValue(QString("Unreadable tag value: %1").arg(status.text()));
            logStatusForTagOperation(DICOMTag(dcmtkDICOMElement->getTag().getGroup(), dcmtkDICOMElement->getTag().getElement()), status);            
        }
    }

    return dicomValueAttribute;
}

QList<DICOMAttribute*> DICOMTagReader::convertToDICOMAttributeQList(DcmItem *dcmItem, DICOMTagReader::ReturnValueOfTags returnValueOfTags) const
{
    if (!dcmItem)
    {
        return QList<DICOMAttribute*>();
    }
    
    QList<DICOMAttribute*> attributeList;
    DcmElement *currentElement = NULL;

    for (unsigned int i = 0; i < dcmItem->card(); i++)
    {
        currentElement = OFstatic_cast(DcmElement*, dcmItem->nextInContainer(currentElement));

        
        if (!currentElement->isLeaf())
        {
            DICOMSequenceAttribute *dicomSequenceAttribute = convertToDICOMSequenceAttribute(OFstatic_cast(DcmSequenceOfItems*, currentElement),
                                                                                             returnValueOfTags);
            attributeList.append(dicomSequenceAttribute);
        }
        else
        {
            DICOMValueAttribute *dicomValueAttribute = convertToDICOMValueAttribute(currentElement, returnValueOfTags);

            if (dicomValueAttribute != NULL)
            {
                attributeList.append(dicomValueAttribute);
            }
        }
    }

    return attributeList;
}
QList<DICOMAttribute*> DICOMTagReader::getDICOMDataSet(DICOMTagReader::ReturnValueOfTags returnValueOfTags) const
{
    return convertToDICOMAttributeQList(m_dicomData, returnValueOfTags);
}

QList<DICOMAttribute*> DICOMTagReader::getDICOMHeader() const
{
    if (m_dicomHeader)
    {
        return convertToDICOMAttributeQList(m_dicomHeader, DICOMTagReader::AllTags);
    }
    else
    {
        return QList<DICOMAttribute*>();
    }
}

void DICOMTagReader::logStatusForTagOperation(const DICOMTag &tag, const OFCondition &status) const
{
    if (status.good())
    {
        return;
    }

    if (QString::compare(status.text(), "Tag Not Found", Qt::CaseInsensitive) != 0)
    {
        DEBUG_LOG(QString("S'ha produit el següent problema a l'intentar obtenir el tag %1 :: %2").arg(tag.getKeyAsQString()).arg(status.text()));
    }
}

}
