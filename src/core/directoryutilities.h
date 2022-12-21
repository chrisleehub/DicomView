#ifndef DVIEWDIRECTORYUTILITIES_H
#define DVIEWDIRECTORYUTILITIES_H

#include <QObject>

class QString;
class QDir;

namespace dview {

 
                                                             
   
class DirectoryUtilities : public QObject {
Q_OBJECT
public:
    DirectoryUtilities();
    ~DirectoryUtilities();

    
    
    
    
    
    bool deleteDirectory(const QString &directoryPath, bool deleteRootDirectory);

    
    static bool copyDirectory(const QString &sourceDirectory, const QString &sourceDestination);
    
    
    bool isDirectoryEmpty(const QString &directoryPath);

signals:
    void directoryDeleted();

private:
    bool removeDirectory(const QDir &dir, bool deleteRootDirectory);
};

}

#endif
