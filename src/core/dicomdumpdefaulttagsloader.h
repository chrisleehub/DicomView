#ifndef DVIEWDICOMDUMPDEFAULTTAGSLOADER_H
#define DVIEWDICOMDUMPDEFAULTTAGSLOADER_H

#include <QFileInfo>
#include <QStringList>

namespace dview {

 
                                                                                                                 
                              
   
class DICOMDumpDefaultTagsLoader {

public:
    DICOMDumpDefaultTagsLoader();

    ~DICOMDumpDefaultTagsLoader();

    
    void loadDefaults();

    
    void loadXMLFiles(const QString &path);

private:
    
    void loadXMLFiles(const QString &path, const QString &nameFilter);
    
    QStringList loadXMLFiles(const QFileInfo &fileInfo, const QString &nameFilter = QString());
    QString loadXMLFile(const QFileInfo &fileInfo);
};

}

#endif
