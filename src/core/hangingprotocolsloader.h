#ifndef DVIEWHANGINGPROTOCOLSLOADER_H
#define DVIEWHANGINGPROTOCOLSLOADER_H

#include <QObject>
#include <QDir>
#include <QFileInfo>
#include <QStringList>

namespace dview {

class HangingProtocolsLoader : public QObject {
Q_OBJECT
public:
    HangingProtocolsLoader(QObject *parent = 0);

    ~HangingProtocolsLoader();

    
    void loadDefaults();

    
    void loadXMLFiles(const QString &path);

private:
    
    void loadXMLFiles(const QString &path, const QString &nameFilter);
    
    QStringList loadXMLFiles(const QFileInfo &fileInfo, const QString &nameFilter = QString());
    QString loadXMLFile(const QFileInfo &fileInfo);
};

}

#endif
