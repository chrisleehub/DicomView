
#ifndef DVIEWPARSEXMLRISPIERREQUEST_H
#define DVIEWPARSEXMLRISPIERREQUEST_H

#include <QObject>
#include <QXmlStreamReader>

namespace dview {

class DicomMask;

 
                                                                                                                               
                                                                                                                            
                                                                     
                                               
                                     
                                                                      
                   

                                                                                                                         
                                                                                  
   
class ParseXmlRisPIERRequest : QObject {
Q_OBJECT
public:
    
    DicomMask parseXml(QString xmlRisPierRequest);

    
    bool error();

private:
    bool m_errorParsing;

    
    
    void parseTagMsg(QXmlStreamReader *xmlReader, DicomMask *mask);

    
    void parseTagParam(QXmlStreamReader *xmlReader, DicomMask *mask);

    
    
    
    void buildBasicDicomMask(DicomMask *mask);

    
    void setErrorParsing(bool errorParsing);

};

}

#endif
