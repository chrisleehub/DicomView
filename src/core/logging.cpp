#include "logging.h"
#include "easylogging++.h"
#include "dicomviewerapplication.h"

#include <QApplication>

namespace dview {

void beginLogging()
{
    
    QDir logDir = dview::UserLogsPath;
    if (!logDir.exists())
    {
        
        logDir.mkpath(dview::UserLogsPath);
    }
    
    el::Configurations logConfig(getLogConfFilePath().toStdString());
    logConfig.setGlobally(el::ConfigurationType::Filename, getLogFilePath().toStdString());
    
    
    #ifdef QT_NO_DEBUG
    logConfig.setGlobally(el::ConfigurationType::ToStandardOutput, "false");
    #endif
    
    el::Loggers::reconfigureAllLoggers(logConfig);
}

QString getLogFilePath()
{
    return QDir::toNativeSeparators(dview::UserLogsFile);
}

QString getLogConfFilePath()
{
    
    

    QString configurationFile;

    if (qApp->applicationFilePath().contains("autotests"))
    {
        configurationFile = sourcePath() + "/tests/auto/log.conf";
    }
    else
    {
        configurationFile = "/etc/dicomviewer/log.conf";

        if (!QFile::exists(configurationFile))
        {
            configurationFile = installationPath() + "/log.conf";
        }
        if (!QFile::exists(configurationFile))
        {
            configurationFile = sourcePath() + "/bin/log.conf";
        }
    }

    return configurationFile;
}

void debugLog(const QString &msg, const QString &file, int line, const QString &function)
{
    LOG(DEBUG) << qPrintable(QString("%1 [ %2:%3 %4 ]").arg(msg).arg(file).arg(line).arg(function));
}

void infoLog(const QString &msg, const QString&, int, const QString&)
{
    LOG(INFO) << qUtf8Printable(msg);
}

void warnLog(const QString &msg, const QString &file, int line, const QString &function)
{
    LOG(WARNING) << qUtf8Printable(QString("%1 [ %2:%3 %4 ]").arg(msg).arg(file).arg(line).arg(function));
}

void errorLog(const QString &msg, const QString &file, int line, const QString &function)
{
    LOG(ERROR) << qUtf8Printable(QString("%1 [ %2:%3 %4 ]").arg(msg).arg(file).arg(line).arg(function));
}

void fatalLog(const QString &msg, const QString &file, int line, const QString &function)
{
    LOG(FATAL) << qUtf8Printable(QString("%1 [ %2:%3 %4 ]").arg(msg).arg(file).arg(line).arg(function));
}

void verboseLog(int vLevel, const QString &msg, const QString&, int, const QString&)
{
    VLOG(vLevel) << qUtf8Printable(msg);
}

void traceLog(const QString &msg, const QString&, int, const QString&)
{
    LOG(TRACE) << qUtf8Printable(msg);
}

}
