#include "harddiskinformation.h"
#include "logging.h"
#include <QFileInfo>
#include <QDir>

#ifdef _WIN32
    #include <windows.h>
#else
    
    #include <sys/statvfs.h>
#endif 

namespace dview {

HardDiskInformation::HardDiskInformation()
{
}

HardDiskInformation::~HardDiskInformation()
{
}

quint64 HardDiskInformation::getTotalNumberOfBytes(const QString &path)
{
    return getTotalBytesPlataformEspecific(path);
}

quint64 HardDiskInformation::getNumberOfFreeBytes(const QString &path)
{
    return getFreeBytesPlataformEspecific(path);
}

quint64 HardDiskInformation::getTotalNumberOfMBytes(const QString &path)
{
    return getTotalBytesPlataformEspecific(path) / 1048576;
}

quint64 HardDiskInformation::getNumberOfFreeMBytes(const QString &path)
{
    return getFreeBytesPlataformEspecific(path) / 1048576;
}

qint64 HardDiskInformation::getDirectorySizeInBytes(const QString &directoryPath)
{
    QDir directory(directoryPath);
    QFileInfoList fileInfoList;
    QStringList directoryList;
    qint64 directorySize = 0;

    
    fileInfoList = directory.entryInfoList(QDir::Files);

    foreach (const QFileInfo &fileInfo, fileInfoList)
    {
        directorySize += fileInfo.size();
    }

    
    directoryList = directory.entryList(QDir::AllDirs | QDir::NoDotAndDotDot);

    
    foreach (const QString &subdirectory, directoryList)
    {
        directorySize += getDirectorySizeInBytes(directoryPath + "/" + subdirectory);
    }

    return directorySize;
}

quint64 HardDiskInformation::getTotalBytesPlataformEspecific(const QString &path)
{
    quint64 total;
    bool existsError = true;

#ifdef _WIN32
    ULARGE_INTEGER totalBytes;

    if (GetDiskFreeSpaceExA(path.toLatin1(), NULL, &totalBytes, NULL))
    {
        total = static_cast<quint64>(totalBytes.QuadPart);
        existsError = false;
    }
#else
    struct statvfs fsd;

    if (statvfs(path.toLatin1(), &fsd) == 0)
    {
        total = static_cast<quint64>(fsd.f_blocks) * static_cast<quint64>(fsd.f_frsize);
        existsError = false;
    }
#endif 

    if (existsError)
    {
        logLastError("getTotalBytesPlataformEspecific: " + path);
        total = 0;
    }

    return total;
}

quint64 HardDiskInformation::getFreeBytesPlataformEspecific(const QString &path)
{
    quint64 total;
    bool existsError = true;

#ifdef _WIN32
    ULARGE_INTEGER freeBytes;

    if (GetDiskFreeSpaceExA(path.toLatin1(), &freeBytes, NULL, NULL))
    {
        total = static_cast<quint64>(freeBytes.QuadPart);
        existsError = false;
    }
#else
    struct statvfs fsd;

    if (statvfs(qPrintable(path), &fsd) == 0)
    {
        total = static_cast<quint64>(fsd.f_bavail) * static_cast<quint64>(fsd.f_bsize);
        existsError = false;
    }
#endif 

    if (existsError)
    {
        logLastError("getFreeBytesPlataformEspecific: " + path);
        total = 0;
    }

    return total;
}

void HardDiskInformation::logLastError(const QString &additionalInformation)
{
    QString qtErrorMessage;
#ifdef Q_OS_WIN32
    
    TCHAR errorMessage[512];
    FormatMessage(FORMAT_MESSAGE_FROM_SYSTEM, 0, GetLastError(), 0, errorMessage, 1024, NULL);
    
#ifdef UNICODE
    qtErrorMessage = QString::fromUtf16((ushort*)errorMessage);
#else
    qtErrorMessage = QString::fromLocal8Bit(errorMessage);
#endif

#else
    
    qtErrorMessage = "TODO! No tenim implementat l'obtenció del missatge d'error en aquest sistema operatiu";
#endif 
    ERROR_LOG("Error: " + qtErrorMessage + ". " + additionalInformation);
}

}; 
