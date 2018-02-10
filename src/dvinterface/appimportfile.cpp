#include "appimportfile.h"

#include "interfacesettings.h"
#include "dicomviewerapplication.h"

#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include "logging.h"

namespace dview {

AppImportFile::AppImportFile(QObject *parent)
 : QObject(parent)
{
    readSettings();
}

AppImportFile::~AppImportFile()
{
}

void AppImportFile::open()
{
    QFileDialog *openDialog = new QFileDialog(0);
    openDialog->setWindowTitle(tr("Select files to open..."));
    openDialog->setDirectory(m_workingDirectory);
    openDialog->setNameFilters({tr("DICOM images (*.dcm)"), tr("MetaImages (*.mhd *.mha)"), tr("TIFF images (*.tif *.tiff)"), tr("JPEG images (*.jpg *.jpeg)"),
                                tr("PNG images (*.png)"), tr("All files (*)")});
    openDialog->selectNameFilter (m_lastExtension);
    openDialog->setFileMode(QFileDialog::ExistingFiles);
    openDialog->setAcceptMode(QFileDialog::AcceptOpen);

    if (openDialog->exec() == QDialog::Accepted)
    {
        QStringList fileNames = openDialog->selectedFiles();

        emit selectedFiles(fileNames);

        m_workingDirectory = QFileInfo(fileNames.first()).dir().path();
        m_lastExtension = openDialog->selectedNameFilter();

        writeSettings();
    }
    delete openDialog;
}

void AppImportFile::openDirectory(bool recursively)
{
    QString directoryName = QFileDialog::getExistingDirectory(0, tr("Choose a directory to scan"), m_workingDicomDirectory, QFileDialog::ShowDirsOnly);
    if (!directoryName.isEmpty())
    {
        INFO_LOG("S'escaneja el directori: " + directoryName + " per obrir els estudis que hi contingui");
        m_workingDicomDirectory = directoryName;
        writeSettings();

        
        QStringList filenames;
        if (recursively)
        {
            
            QStringList dirList;
            scanDirectories(directoryName, dirList);
            
            foreach (const QString &dirName, dirList)
            {
                filenames << generateFilenames(dirName);
            }
        }
        else
        {
            
            filenames << generateFilenames(directoryName);
        }

        if (!filenames.isEmpty())
        {
            emit selectedFiles(filenames);
        }
        else
        {
            QMessageBox::warning(0, ApplicationNameString, tr("No supported input files found"));
        }
    }
}

QStringList AppImportFile::generateFilenames(const QString &dirPath)
{
    QStringList list;
    
    QDir dir(dirPath);
    QFileInfoList fileInfoList = dir.entryInfoList(QDir::Files);

    
    foreach (const QFileInfo &fileInfo, fileInfoList)
    {
        list << fileInfo.absoluteFilePath();
    }

    return list;
}

void AppImportFile::scanDirectories(const QString &rootPath, QStringList &dirsList)
{
    QDir rootDir(rootPath);
    if (rootDir.exists())
    {
        
        dirsList << rootPath;
        
        QStringList subdirs = rootDir.entryList(QDir::AllDirs | QDir::NoDotAndDotDot);
        if (!subdirs.isEmpty())
        {
            
            foreach (const QString &subDir, subdirs)
            {
                scanDirectories(rootPath + "/" + subDir, dirsList);
            }
        }
    }
}

void AppImportFile::readSettings()
{
    Settings settings;

    m_workingDirectory = settings.getValue(InterfaceSettings::OpenFileLastPath).toString();
    m_workingDicomDirectory = settings.getValue(InterfaceSettings::OpenDirectoryLastPath).toString();
    m_lastExtension = settings.getValue(InterfaceSettings::OpenFileLastFileExtension).toString();
}

void AppImportFile::writeSettings()
{
    Settings settings;

    settings.setValue(InterfaceSettings::OpenFileLastPath, m_workingDirectory);
    settings.setValue(InterfaceSettings::OpenDirectoryLastPath, m_workingDicomDirectory);
    settings.setValue(InterfaceSettings::OpenFileLastFileExtension, m_lastExtension);
}

};  
