#ifndef DVIEWCUSTOMWINDOWLEVELSREADER_H
#define DVIEWCUSTOMWINDOWLEVELSREADER_H

#include <QXmlSchemaValidator>
#include <QList>

class QXmlStreamReader;

namespace dview {

class WindowLevel;

 
                                                                                                
                                                                      
   
class CustomWindowLevelsReader {

public:
    CustomWindowLevelsReader();

    ~CustomWindowLevelsReader();

    
    QList<WindowLevel*> readFile(const QString &path);

private:
    
    QXmlSchemaValidator m_customWindowLevelsSchemaValidator;
};

}

#endif
