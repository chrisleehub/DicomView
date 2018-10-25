#include "dicomdumpdefaulttagsloader.h"
#include "dicomdumpdefaulttagsreader.h"
#include "dicomdumpdefaulttagsrepository.h"
#include "logging.h"
#include "dicomviewerapplication.h"
#include "coresettings.h"

#include <QDir>
#include <QFileInfo>
#include <QFileInfoList>

namespace dview {

DICOMDumpDefaultTagsLoader::DICOMDumpDefaultTagsLoader()
{
}

DICOMDumpDefaultTagsLoader::~DICOMDumpDefaultTagsLoader()
{
}

void DICOMDumpDefaultTagsLoader::loadDefaults()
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
        INFO_LOG(QString("Directori a on es van a buscar els DICOM dump default tags per defecte: %1").arg(defaultPath));
        loadXMLFiles(defaultPath, "dump_*.xml");
    }
    else
    {
        INFO_LOG(QString("El directori per defecte dels dicom dump default tags files no existeix. No es carregaran."));
    }

    
    Settings systemSettings;
    QString userPath = systemSettings.getValue(CoreSettings::UserDICOMDumpDefaultTagsPath).toString();
    if (!userPath.isEmpty())
    {
        loadXMLFiles(userPath);
    }
}

void DICOMDumpDefaultTagsLoader::loadXMLFiles(const QString &path)
{
    loadXMLFiles(path, QString());
}

void DICOMDumpDefaultTagsLoader::loadXMLFiles(const QString &path, const QString &nameFilter)
{
    QFileInfo fileToRead(path);
    QStringList defaultTagsLoaded = loadXMLFiles(fileToRead, nameFilter);

    INFO_LOG(QString("DICOM Dump Default Tags carregats: %1").arg(defaultTagsLoaded.join(", ")));
}

QStringList DICOMDumpDefaultTagsLoader::loadXMLFiles(const QFileInfo &fileInfo, const QString &nameFilter)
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

QString DICOMDumpDefaultTagsLoader::loadXMLFile(const QFileInfo &fileInfo)
{
    DICOMDumpDefaultTagsReader dicomDumpDefaultTagsReader;
    DICOMDumpDefaultTags *dicomDumpDefaultTags = dicomDumpDefaultTagsReader.readFile(fileInfo.absoluteFilePath());

    if (dicomDumpDefaultTags != NULL)
    {
        DICOMDumpDefaultTagsRepository::getRepository()->addItem(dicomDumpDefaultTags);
        return fileInfo.fileName();
    }

    return QString();
}

}
