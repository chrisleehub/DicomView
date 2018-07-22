#include "hangingprotocolsloader.h"

#include "logging.h"
#include "hangingprotocol.h"
#include "hangingprotocollayout.h"
#include "hangingprotocolsrepository.h"
#include "hangingprotocolimageset.h"
#include "hangingprotocoldisplayset.h"
#include "hangingprotocolxmlreader.h"
#include "identifier.h"
#include "dicomviewerapplication.h"
#include "logging.h"
#include "coresettings.h"

#include <QFile>
#include <QMessageBox>
#include <QTextStream>

namespace dview {

HangingProtocolsLoader::HangingProtocolsLoader(QObject *parent)
 : QObject(parent)
{

}

HangingProtocolsLoader::~HangingProtocolsLoader()
{

}

void HangingProtocolsLoader::loadDefaults()
{
    
    QString defaultPath = "/etc/xdg/" + OrganizationNameString + "/" + ApplicationNameString + "/resource/";
    if (!QFile::exists(defaultPath))
    {
        defaultPath = installationPath() + "/resource/";
    }
    if (!QFile::exists(defaultPath))
    {
        defaultPath = sourcePath() + "/resource/";
    }

    if (QFile::exists(defaultPath))
    {
        INFO_LOG(QString("Directori a on es van a buscar els hanging protocols per defecte: %1").arg(defaultPath));
        loadXMLFiles(defaultPath, "hp_*.xml");
    }
    else
    {
        INFO_LOG(QString("El directori per defecte dels hanging protocols (%1) no existeix. No es carregaran.").arg(defaultPath));
    }

    
    Settings systemSettings;
    QString userPath = systemSettings.getValue(CoreSettings::UserHangingProtocolsPath).toString();
    if (!userPath.isEmpty())
    {
        loadXMLFiles(userPath);
    }
}

void HangingProtocolsLoader::loadXMLFiles(const QString &path)
{
    loadXMLFiles(path, QString());
}

void HangingProtocolsLoader::loadXMLFiles(const QString &path, const QString &nameFilter)
{
    QFileInfo fileToRead(path);
    QStringList hangingProtocolsLoaded = loadXMLFiles(fileToRead, nameFilter);

    INFO_LOG(QString("Hanging protocols carregats: %1").arg(hangingProtocolsLoaded.join(", ")));
}

QStringList HangingProtocolsLoader::loadXMLFiles(const QFileInfo &fileInfo, const QString &nameFilter)
{
    QStringList filesLoaded;

    if (fileInfo.isDir())
    {
        QDir directory(fileInfo.absoluteFilePath());
        foreach (const QFileInfo &file, directory.entryInfoList())
        {
            if ((file.fileName() != ".") && (file.fileName() != ".."))
            {
                filesLoaded << loadXMLFiles(file, nameFilter);
            }
        }
    }
    else
    {
        if (fileInfo.suffix() == "xml" && (nameFilter.isEmpty() || QDir::match(nameFilter, fileInfo.fileName())))
        {
            QString fileLoaded = loadXMLFile(fileInfo);
            if (!fileLoaded.isEmpty())
            {
                filesLoaded << fileLoaded;
            }
        }
    }
    return filesLoaded;
}

QString HangingProtocolsLoader::loadXMLFile(const QFileInfo &fileInfo)
{
    HangingProtocolXMLReader xmlReader;
    HangingProtocol *hangingProtocol = xmlReader.readFile(fileInfo.absoluteFilePath());

    if (hangingProtocol != NULL)
    {
        Identifier id = HangingProtocolsRepository::getRepository()->addItem(hangingProtocol);
        hangingProtocol->setIdentifier(id.getValue());
        return hangingProtocol->getName();
    }

    return QString();
}

}
