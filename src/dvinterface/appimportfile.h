#ifndef DVIEWAPPIMPORTFILE_H
#define DVIEWAPPIMPORTFILE_H

#include <QObject>
#include <QStringList>

namespace dview {

 
                                                                                                               
   
class AppImportFile : public QObject {
Q_OBJECT
public:
    AppImportFile(QObject *parent = 0);
    ~AppImportFile();

    
    void open();

    
    
    void openDirectory(bool recursively = true);

signals:
    
    void selectedFiles(QStringList);

private:
    
    
    
    QStringList generateFilenames(const QString &dirPath);

    
    
    void scanDirectories(const QString &rootPath, QStringList &dirsList);

    
    void readSettings();
    void writeSettings();

private:
    
    QString m_workingDirectory;

    
    QString m_workingDicomDirectory;

    
    QString m_lastExtension;
};

};  

#endif
