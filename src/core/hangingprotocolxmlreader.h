#ifndef DVIEWHANGINGPROTOCOLXMLREADER_H
#define DVIEWHANGINGPROTOCOLXMLREADER_H

#include <QXmlStreamReader>
#include <QtContainerFwd>

namespace dview {

class HangingProtocol;
class HangingProtocolDisplaySet;
class HangingProtocolImageSet;
class HangingProtocolImageSetRestriction;

 
                                                                                        
  
class HangingProtocolXMLReader {

public:
    HangingProtocolXMLReader();
    ~HangingProtocolXMLReader();

    
    HangingProtocol* readFile(const QString &path);
    
    HangingProtocol* read(QIODevice *device);

private:
    
    HangingProtocol* readHangingProtocol();
    
    HangingProtocolImageSetRestriction readRestriction();
    
    HangingProtocolImageSet* readImageSet(const QMap<int, HangingProtocolImageSetRestriction> &restrictions);
    
    HangingProtocolDisplaySet* readDisplaySet(HangingProtocol *hangingProtocol);

private:
    
    QXmlStreamReader m_xmlReader;

};

}

#endif
