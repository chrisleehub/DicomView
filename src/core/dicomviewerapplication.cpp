#include "dicomviewerapplication.h"

#include <QApplication>

namespace dview {

QString installationPath()
{
    return qApp->applicationDirPath();
}









QString sourcePath()
{
    QString sourceDirPath;

    if (qApp->applicationFilePath().contains("autotests"))
    {
        sourceDirPath = qApp->applicationDirPath() + "/../..";
    }
    else
    {
#ifdef Q_OS_OSX
        sourceDirPath = qApp->applicationDirPath() + "/../../../..";
#else
        sourceDirPath = qApp->applicationDirPath() + "/..";
#endif
    }

    if (QDir(sourceDirPath).dirName() != "dicomviewer")
    {
        
        sourceDirPath += "/../dicomviewer";
    }

    return sourceDirPath;
}

}
