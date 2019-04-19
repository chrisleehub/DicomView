#ifndef DVIEWDICOMTAGREADER_H
#define DVIEWDICOMTAGREADER_H

#include <QMap>
#include <QString>

#include "dicomdictionary.h"

class DcmDataset;
class DcmSequenceOfItems;
class DcmElement;
class DcmMetaInfo;
class DcmItem;
class OFCondition;

namespace dview {

class DICOMTag;
class DICOMAttribute;
class DICOMSequenceAttribute;
class DICOMSequenceItem;
class DICOMValueAttribute;

 
                                                                   
                                                                                                                               
                                                                                                                        
                                                                                                                  
   
class DICOMTagReader {
public:
    
    
    enum ReturnValueOfTags { AllTags, ExcludeHeavyTags };

    DICOMTagReader();
    
    DICOMTagReader(const QString &filename);
    
    
    DICOMTagReader(const QString &filename, DcmDataset *dcmDataset);

    virtual ~DICOMTagReader();

    
    bool setFile(const QString &filename);

    
    bool canReadFile() const;

    
    QString getFileName() const;

    
    
    
    void setDcmDataset(const QString &filename, DcmDataset *dcmDataset);

    
    DcmDataset* getDcmDataset() const;

    
    virtual bool tagExists(const DICOMTag &tag) const;

    
    bool hasAttribute(const DICOMTag &tag) const;

    
    
    virtual QString getValueAttributeAsQString(const DICOMTag &tag) const;

    
    
    QByteArray getValueAttributeAsByteArray(const DICOMTag &tag) const;

    
    
    
    
    DICOMValueAttribute* getValueAttribute(const DICOMTag &attributeTag) const;

    
    
    virtual DICOMSequenceAttribute* getSequenceAttribute(const DICOMTag &sequenceTag, DICOMTagReader::ReturnValueOfTags returnValueOfTags = AllTags) const;

    
    
    DICOMSequenceItem* getFirstSequenceItem(const DICOMTag &sequenceTag, ReturnValueOfTags returnValueOfTags = AllTags) const;

    
    
    
    
    
    QList<DICOMAttribute*> getDICOMDataSet(DICOMTagReader::ReturnValueOfTags returnValueOfTags = AllTags) const;

    
    
    QList<DICOMAttribute*> getDICOMHeader() const;

private:
    
    void initialize();

    
    void initializeTextCodec();
    
    
    DICOMSequenceAttribute* convertToDICOMSequenceAttribute(DcmSequenceOfItems *dcmtkSequence, DICOMTagReader::ReturnValueOfTags returnValueOfTags) const;

    
    DICOMValueAttribute* convertToDICOMValueAttribute(DcmElement *dcmtkDICOMElement, DICOMTagReader::ReturnValueOfTags returnValueOfTags) const;

    
    QList<DICOMAttribute*> convertToDICOMAttributeQList(DcmItem *dcmItem, DICOMTagReader::ReturnValueOfTags returnValueOfTags) const;

    
    void deleteDataLastLoadedFile();

    
    void logStatusForTagOperation(const DICOMTag &tag, const OFCondition &status) const;

private:
    
    QString m_filename;

    
    DcmDataset *m_dicomData;
    DcmMetaInfo *m_dicomHeader;

    
    bool m_hasValidFile;

    
    mutable QMap<DICOMTag, DICOMSequenceAttribute*> m_sequencesCache;

    
    QTextCodec *m_textCodec;

};

}

#endif
