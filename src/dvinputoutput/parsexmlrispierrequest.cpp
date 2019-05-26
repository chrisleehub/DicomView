#include "parsexmlrispierrequest.h"

#include "dicommask.h"
#include "logging.h"

namespace dview {

bool ParseXmlRisPIERRequest::error()
{
    return m_errorParsing;
}

DicomMask ParseXmlRisPIERRequest::parseXml(QString xmlRisPIERRequest)
{
    DicomMask mask;

    
    buildBasicDicomMask(&mask);

    QXmlStreamReader *xmlReader = new QXmlStreamReader(xmlRisPIERRequest);

    
    setErrorParsing(true);

    INFO_LOG("Xml a parsejar: " + xmlRisPIERRequest);

    xmlReader->readNext();

    
    if (!xmlReader->isStartDocument())
    {
        ERROR_LOG("Sembla que no es tracta d'un document Xml");
        return mask;
    }

    
    xmlReader->readNext();

    while (!xmlReader->atEnd())
    {
        
        if (xmlReader->isStartElement())
        {
            
            if (xmlReader->name().toString().compare("Msg", Qt::CaseInsensitive) == 0)
            {
                parseTagMsg(xmlReader, &mask);
            }
            else
            {
                ERROR_LOG("S'esperava el tag Msg i s'ha trobat el tag " + xmlReader->name().toString());
                xmlReader->readNext();
            }
        }
        else
        {
            xmlReader->readNext();
        }
    }

    if (xmlReader->error())
    {
        ERROR_LOG("S'ha produït un error parsejant el Xml: " + xmlReader->errorString());
    }

    return mask;
}

void ParseXmlRisPIERRequest::parseTagMsg(QXmlStreamReader *xmlReader, DicomMask *mask)
{
    
    

    
    
    

    
    if (xmlReader->attributes().value("Name").toString().compare("OpenStudies", Qt::CaseInsensitive) != 0)
    {
        ERROR_LOG("Es demana una acció no contemplada " + xmlReader->attributes().value("Name").toString());
    }

    xmlReader->readNext();

    
    while (!xmlReader->atEnd())
    {
        
        if (xmlReader->isStartElement())
        {
            if (xmlReader->name().toString().compare("Param", Qt::CaseInsensitive) == 0)
            {
                
                parseTagParam(xmlReader, mask);
            }
            else
            {
                ERROR_LOG("S'esperava el tag Param i s'ha trobat el tag " + xmlReader->name().toString());
                xmlReader->readNext();
            }
        }
        else
        {
            xmlReader->readNext();
        }
    }
}

void ParseXmlRisPIERRequest::parseTagParam(QXmlStreamReader *xmlReader, DicomMask *mask)
{
    
    

    

    
    
    if (xmlReader->attributes().value("Name").toString().compare("AccessionNumber", Qt::CaseInsensitive) == 0)
    {
        xmlReader->readNext();
        if (xmlReader->isCharacters())
        {
            INFO_LOG("L'accession number que conté el xml es: " + xmlReader->text().toString());
            mask->setAccessionNumber(xmlReader->text().toString());
            
            setErrorParsing(false);
        }
    }
    else
    {
        ERROR_LOG("El xml conté un paràmetre que no tractem" + xmlReader->attributes().value("Name").toString());
        xmlReader->readNext();
    }
}

void ParseXmlRisPIERRequest::buildBasicDicomMask(DicomMask *mask)
{
    mask->setStudyInstanceUID("");
    mask->setStudyID("");
    mask->setPatientName("");
    mask->setPatientID("");
}

void ParseXmlRisPIERRequest::setErrorParsing(bool errorParsing)
{
    m_errorParsing = errorParsing;
}

}
