// note: reviewed
﻿#ifndef DVIEWCUSTOMWINDOWLEVELSLOADER_H
#define DVIEWCUSTOMWINDOWLEVELSLOADER_H

#include <QFileInfo>
#include <QStringList>

namespace dview {

 
                                                                                                               
   
class CustomWindowLevelsLoader {

public:
    CustomWindowLevelsLoader();

    ~CustomWindowLevelsLoader();

    
    void loadDefaults();

    
    void loadXMLFiles(const QString &path);

private:
    
    
    QStringList loadXMLFiles(const QFileInfo &fileInfo);
    
    QString loadXMLFile(const QFileInfo &fileInfo);
};

}

#endif
