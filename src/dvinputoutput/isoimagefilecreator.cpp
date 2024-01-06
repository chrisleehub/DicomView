#include "isoimagefilecreator.h"

#include <QApplication>
#include <QProgressDialog>
#include <QProcess>
#include <QFile>
#include <QDir>
#include <QFileInfo>

#include "logging.h"

namespace dview {

IsoImageFileCreator::IsoImageFileCreator()
{
}

IsoImageFileCreator::IsoImageFileCreator(const QString &inputPath, const QString &outputIsoImageFilePath)
{
    m_inputPath = inputPath;
    m_outputIsoImageFilePath = outputIsoImageFilePath;
}

IsoImageFileCreator::~IsoImageFileCreator()
{
}

QString IsoImageFileCreator::getIsoImageLabel() const
{
    return m_isoImageLabel;
}

void IsoImageFileCreator::setIsoImageLabel(const QString &isoImageLabel)
{
    m_isoImageLabel = isoImageLabel;
}

QString IsoImageFileCreator::getInputPath() const
{
    return m_inputPath;
}

void IsoImageFileCreator::setInputPath(const QString &inputPath)
{
    m_inputPath = inputPath;
}

QString IsoImageFileCreator::getOutputIsoImageFilePath() const
{
    return m_outputIsoImageFilePath;
}

void IsoImageFileCreator::setOutputIsoImageFilePath(const QString &outputIsoImageFilePath)
{
    m_outputIsoImageFilePath = outputIsoImageFilePath;
}

IsoImageFileCreator::ImageFileCreationError IsoImageFileCreator::getLastError() const
{
    return m_lastError;
}

QString IsoImageFileCreator::getLastErrorDescription() const
{
    return m_lastErrorDescription;
}

void IsoImageFileCreator::startCreateIsoImageFile()
{
    
    if (!QFile::exists(m_inputPath))
    {
        m_lastErrorDescription = QObject::tr("The input path \"%1\" to create the ISO image does not exist.").arg(m_inputPath);
        m_lastError = InputPathNotFound;
        emit finishedCreateIsoImageFile(false);
    }
    else
    {
        QFileInfo outputIsoImageFilePathInfo(m_outputIsoImageFilePath);
        QFileInfo outputIsoImageDirPathInfo(outputIsoImageFilePathInfo.dir(), "");

        
        if (!outputIsoImageFilePathInfo.dir().exists())
        {
            m_lastErrorDescription = QObject::tr("The directory \"%1\" to save the ISO image file does not exist.")
                                                .arg(QDir::toNativeSeparators(outputIsoImageFilePathInfo.absolutePath()));
            m_lastError = OutputPathNotFound;
            emit finishedCreateIsoImageFile(false);
        }
        else
        {
            
            
            if (!outputIsoImageDirPathInfo.isWritable())
            {
                m_lastErrorDescription = QObject::tr("You don't have write permission in the output ISO image directory \"%1\".")
                                                    .arg(QDir::toNativeSeparators(outputIsoImageFilePathInfo.absolutePath()));
                m_lastError = OutputDirPathAccessDenied;
                emit finishedCreateIsoImageFile(false);
            }
            else
            {
                
                
                if (QFile::exists(outputIsoImageFilePathInfo.absoluteFilePath()) && !outputIsoImageFilePathInfo.isWritable())
                {
                    m_lastErrorDescription = QObject::tr("You don't have permissions to write in the output ISO image directory \"%1\".")
                                                        .arg(QDir::toNativeSeparators(outputIsoImageFilePathInfo.absolutePath()));
                    m_lastError = OutputFilePathAccessDenied;
                    emit finishedCreateIsoImageFile(false);
                }
                else
                {
                    QStringList processParameters;

                    
                    if (!m_isoImageLabel.isEmpty())
                    {
                        processParameters << "-V";
                        processParameters << m_isoImageLabel;
                    }

                    
                    
                    
                    processParameters << "-joliet";
                    processParameters << "-r";

                    processParameters << "-o";
                    
                    processParameters << m_outputIsoImageFilePath;
                    
                    processParameters << m_inputPath;

                    QString mkisofsFilePath = QCoreApplication::applicationDirPath() + "/mkisofs";

                    
                    
                    if (!QFile::exists(mkisofsFilePath + ".exe"))
                    {
                        
                        if (!QFile::exists(mkisofsFilePath))
                        {
                            
                            mkisofsFilePath = "/usr/bin/mkisofs";

                            
                            if (!QFile::exists(mkisofsFilePath))
                            {
                                m_lastErrorDescription = QObject::tr("The mkisofs program cannot be found on the system.");
                                m_lastError = InternalError;

                                emit finishedCreateIsoImageFile(false);
                            }
                        }
                    }
                    else
                    {
                        
                        m_process = new QProcess();
                        connect(m_process, SIGNAL(finished(int, QProcess::ExitStatus)), this, SLOT(finishCreationProcess(int)));
                        m_process->start(mkisofsFilePath, processParameters);
                    }
                }
            }
        }
    }
}

void IsoImageFileCreator::finishCreationProcess(int exitCode)
{
    
    
    if (exitCode != 0)
    {
        m_lastErrorDescription = QObject::tr("An error occurred during the ISO image file creation process.");
        m_lastError = InternalError;

        ERROR_LOG("Error al crear ISO; Exit code qprocess: " + exitCode);
        emit finishedCreateIsoImageFile(false);
    }
    else
    {
        emit finishedCreateIsoImageFile(true);
    }
}

}
