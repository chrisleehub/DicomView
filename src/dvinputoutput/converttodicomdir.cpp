#include "converttodicomdir.h"

#include <QProgressDialog>
#include <QTextStream>
#include <QFile>

#include "logging.h"
#include "status.h"
#include "dicommask.h"
#include "convertdicomtolittleendian.h"
#include "directoryutilities.h"
#include "dicomviewerapplication.h"
#include "localdatabasemanager.h"
#include "patient.h"
#include "study.h"
#include "image.h"
#include "inputoutputsettings.h"
#include "dicomanonymizer.h"

namespace dview {

ConvertToDicomdir::ConvertToDicomdir()
{
    m_study = 0;
    m_series = 0;
    m_currentItemNumber = 0;
    m_patient = 0;

    m_convertDicomdirImagesToLittleEndian = false;
    m_anonymizeDICOMDIR = false;
    m_progress = NULL;
    m_DICOMAnonymizer = NULL;
}

void ConvertToDicomdir::setAnonymizeDICOMDIR(bool anonymizeDICOMDIR, QString patientNameAnonymized)
{
    m_anonymizeDICOMDIR = anonymizeDICOMDIR;
    m_patientNameAnonymized = patientNameAnonymized;
}

void ConvertToDicomdir::addStudy(const QString &studyUID)
{
    
    
    StudyToConvert studyToConvert;
    int index = 0;
    bool stop = false;

    LocalDatabaseManager localDatabaseManager;
    DicomMask studyMask;
    studyMask.setStudyInstanceUID(studyUID);
    QList<Patient*> patientList = localDatabaseManager.queryPatientsAndStudies(studyMask);
    if (localDatabaseManager.getLastError() != LocalDatabaseManager::Ok)
    {
        ERROR_LOG(QString("Error al afegir un study per generar un DICOMDIR; Error: %1; StudyUID: %2")
                  .arg(localDatabaseManager.getLastError())
                  .arg(studyUID));
        return;
    }

    
    
    Patient *patient = patientList.first();

    studyToConvert.studyUID = studyUID;
    studyToConvert.patientId = patient->getID();

    delete patient;

    
    while (index < m_studiesToConvert.count() && !stop)
    {
        
        if (studyToConvert.patientId < m_studiesToConvert.at(index).patientId)
        {
            stop = true;
        }
        else
        {
            index++;
        }
    }

    
    if (stop)
    {
        m_studiesToConvert.insert(index, studyToConvert);
    }
    else
    {
        
        m_studiesToConvert.push_back(studyToConvert);
    }
}




Status ConvertToDicomdir::convert(const QString &dicomdirPath, CreateDicomdir::recordDeviceDicomDir selectedDevice, bool copyFolderContent)
{
    
    Status state;
    int totalNumberOfItems = 0;

    m_dicomDirPath = dicomdirPath;

    QString pathFolderContentToCopyToDICOMDIR = Settings().getValue(InputOutputSettings::DICOMDIRFolderPathToCopy).toString();
    if (copyFolderContent && !AreValidRequirementsOfFolderContentToCopyToDICOMDIR(pathFolderContentToCopyToDICOMDIR))
    {
        ERROR_LOG(QString("No es pot crear el DICOMDIR perquè el path %1 conte un element amb el nom DICOM o DICOMDIR")
                     .arg(pathFolderContentToCopyToDICOMDIR));
        state.setStatus("", false, 4003);
        return state;
    }

    DicomMask studyMask;
    QList<Study*> studyList;

    LocalDatabaseManager localDatabaseManager;

    foreach (StudyToConvert studyToConvert, m_studiesToConvert)
    {
        studyMask.setStudyInstanceUID(studyToConvert.studyUID);
        Patient *patient = localDatabaseManager.retrieve(studyMask);
        if (localDatabaseManager.getLastError() != LocalDatabaseManager::Ok)
        {
            ERROR_LOG(QString("No s'han trobat les dades del estudi %1 a la base de dades ").arg(studyToConvert.studyUID));
            QString error = QString("Error al fer un retrieve study per generar un DICOMDIR; Error: %1; StudyUID: %2")
                    .arg(localDatabaseManager.getLastError())
                    .arg(studyToConvert.studyUID);
            state.setStatus(error, false, -1);
            break;
        }
        else
        {
            state.setStatus("", true, -1);
        }

        
        
        Study *study = patient->getStudies().first();
        studyList.append(study);
        foreach (Series *series, study->getSeries())
        {
            totalNumberOfItems += series->getNumberOfItems();
        }
    }

    if (!state.good())
    {
        DirectoryUtilities().deleteDirectory(m_dicomDirPath, false);
        return state;
    }

    
    
    m_progress = new QProgressDialog(tr("Creating DICOMDIR..."), "", 0, totalNumberOfItems + 1);
    m_progress->setMinimumDuration(0);
    m_progress->setCancelButton(0);
    m_progress->setModal(true);

    if (m_anonymizeDICOMDIR)
    {
        INFO_LOG("El DICOMDIR es creara anonimitzat");
        m_DICOMAnonymizer = new DICOMAnonymizer();
        m_DICOMAnonymizer->setPatientNameAnonymized(m_patientNameAnonymized);
        m_DICOMAnonymizer->setReplacePatientIDInsteadOfRemove(true);
        m_DICOMAnonymizer->setReplaceStudyIDInsteadOfRemove(true);
        m_DICOMAnonymizer->setRemovePrivateTags(true);
    }
    else
    {
        m_DICOMAnonymizer = NULL;
    }

    
    state = copyStudiesToDicomdirPath(studyList);

    if (!state.good())
    {
        m_progress->close();
        DirectoryUtilities().deleteDirectory(m_dicomDirPath, false);
        return state;
    }
    
    state = createDicomdir(m_dicomDirPath, selectedDevice);

    if (!state.good() && state.code() != 4001)
    {
        
        DirectoryUtilities().deleteDirectory(m_dicomDirPath, false);
    }
    else
    {
        if (copyFolderContent)
        {
            
            

            if (!copyFolderContentToDICOMDIR())
            {
                m_progress->close();
                DirectoryUtilities().deleteDirectory(m_dicomDirPath, false);
                state.setStatus("", false, 4002);
                return state;
            }
        }

        createReadmeTxt();
    }

    m_progress->close();

    if (m_DICOMAnonymizer)
    {
        delete m_DICOMAnonymizer;
        m_DICOMAnonymizer = NULL;
    }

    if (m_progress)
    {
        delete m_progress;
        m_progress = NULL;
    }

    return state;
}

Status ConvertToDicomdir::createDicomdir(const QString &dicomdirPath, CreateDicomdir::recordDeviceDicomDir selectedDevice)
{
    CreateDicomdir createDicomdir;
    Status state, stateNotDicomConformance;

    
    
    
    
    
    
    createDicomdir.setCheckTransferSyntax(getConvertDicomdirImagesToLittleEndian());

    createDicomdir.setDevice(selectedDevice);
    
    state = createDicomdir.create(dicomdirPath);
    
    if (!state.good())
    {
        WARN_LOG("Algunes de les imatges no compleixen l'estandard DICOM al 100% es provara de crear el DICOMDIR sense el mode estricte");
        createDicomdir.setStrictMode(false);
        state = createDicomdir.create(dicomdirPath);
        if (state.good())
        {
            return stateNotDicomConformance.setStatus("Alguna de les imatges no complia l'estàndard DICOM", false, 4001);
        }
    }

    
    m_progress->setValue(m_progress->value() + 1);

    return state;
}

void ConvertToDicomdir::setConvertDicomdirImagesToLittleEndian(bool convertDicomdirImagesToLittleEndian)
{
    m_convertDicomdirImagesToLittleEndian = convertDicomdirImagesToLittleEndian;

    if (convertDicomdirImagesToLittleEndian)
    {
        INFO_LOG("Les imatges del dicomdir es transformaran a LittleEndian");
    }
    else
    {
        INFO_LOG("Les imatges del dicomdir mantindran la seva transfer syntax");
    }
}

bool ConvertToDicomdir::getConvertDicomdirImagesToLittleEndian()
{
    return m_convertDicomdirImagesToLittleEndian;
}

bool ConvertToDicomdir::AreValidRequirementsOfFolderContentToCopyToDICOMDIR(QString path)
{
    QDir dir(path);
    QStringList directoryContent = dir.entryList(QDir::AllEntries | QDir::NoDotAndDotDot);

    return !directoryContent.contains("DICOMDIR", Qt::CaseInsensitive) &&
           !directoryContent.contains("DICOM", Qt::CaseInsensitive);
}

Status ConvertToDicomdir::copyStudiesToDicomdirPath(QList<Study*> studyList)
{
    StudyToConvert studyToConvert;
    QString m_OldPatientId;
    QString patientNameDir;
    QDir patientDir;
    Status state;
    QChar fillChar = '0';
    Study *study;

    m_patient = 0;

    
    while (!m_studiesToConvert.isEmpty())
    {
        studyToConvert = m_studiesToConvert.takeFirst();

        
        
        
        study = studyList.takeFirst();

        if (study->getInstanceUID() != studyToConvert.studyUID)
        {
            state.setStatus("La xapussa del copyStudiesToDicomdirPath no funciona, hi ha ordre diferent entre la llista studyList i m_studiesToConvert",
                            false, -1);
            break;
        }

        
        if (m_OldPatientId != studyToConvert.patientId)
        {
            patientNameDir = QString("/PAT%1").arg(m_patient, 5, 10, fillChar);
            m_dicomdirPatientPath = m_dicomDirPath + "/DICOM/" + patientNameDir;
            patientDir.mkpath(m_dicomdirPatientPath);
            m_patient++;
            m_study = 0;
            
            m_patientDirectories.push_back(m_dicomdirPatientPath);
        }

        state = copyStudyToDicomdirPath(study);

        delete study;
        if (!state.good())
        {
            break;
        }
        m_OldPatientId = studyToConvert.patientId;
    }

    return state;
}

Status ConvertToDicomdir::copyStudyToDicomdirPath(Study *study)
{
    
    QDir studyDir;
    QChar fillChar = '0';
    QString studyName = QString("/STU%1").arg(m_study, 5, 10, fillChar);
    Status state;

    m_study++;
    m_series = 0;

    
    m_dicomDirStudyPath = m_dicomdirPatientPath + studyName;
    studyDir.mkdir(m_dicomDirStudyPath);

    
    foreach (Series *series, study->getSeries())
    {
        if (series->getNumberOfItems() > 0)
        {
            state = copySeriesToDicomdirPath(series);

            if (!state.good())
            {
                break;
            }
        }
    }

    return state;
}

Status ConvertToDicomdir::copySeriesToDicomdirPath(Series *series)
{
    QDir seriesDir;
    QChar fillChar = '0';
    
    QString seriesName = QString("/SER%1").arg(m_series, 5, 10, fillChar);
    Status state;

    m_series++;
    
    m_dicomDirSeriesPath = m_dicomDirStudyPath + seriesName;
    seriesDir.mkdir(m_dicomDirSeriesPath);

    state = copyImages(series->getImages());

    return state;
}

Status ConvertToDicomdir::copyImages(QList<Image*> images)
{
    Status state;
    m_currentItemNumber = 0;
    
    
    QString lastPath;
    foreach (Image *imageToCopy, images)
    {
        if (lastPath != imageToCopy->getPath())
        {
            lastPath = imageToCopy->getPath();
            
            m_currentItemNumber++;
            state = copyImageToDicomdirPath(imageToCopy);
            
            
            m_progress->setValue(m_progress->value() + 1);
            m_progress->repaint();
            
            if (!state.good())
            {
                break;
            }
        }
    }

    return state;
}

Status ConvertToDicomdir::copyImageToDicomdirPath(Image *image)
{
    
    QString imageOutputPath = getCurrentItemOutputPath();
    Status state;

    if (getConvertDicomdirImagesToLittleEndian())
    {
        
        state = ConvertDicomToLittleEndian().convert(image->getPath(), imageOutputPath);

        if (m_anonymizeDICOMDIR && state.good())
        {
            anonymizeFile(imageOutputPath, imageOutputPath, state, true);
        }
    }
    else
    {
        
        
        
        if (m_anonymizeDICOMDIR)
        {
            anonymizeFile(image->getPath(), imageOutputPath, state, false);
        }
        else
        {
            copyFileToDICOMDIRDestination(image->getPath(), imageOutputPath, state);
        }
    }

    return state;
}

QString ConvertToDicomdir::getDICOMDIROutputFilenamePrefix() const
{
    return "IMG";
}

QString ConvertToDicomdir::getCurrentItemOutputPath()
{
    return m_dicomDirSeriesPath + QString("/%1%2").arg(getDICOMDIROutputFilenamePrefix()).arg(m_currentItemNumber, 5, 10, QChar('0'));
}

void ConvertToDicomdir::copyFileToDICOMDIRDestination(const QString &sourceFile, const QString &destinationFile, Status &status)
{
    if (QFile::copy(sourceFile, destinationFile))
    {
        status.setStatus("", true, 0);
    }
    else
    {
        QString errorString = QString("Unable to copy file from %1 to %2").arg(sourceFile, destinationFile);
        ERROR_LOG(qPrintable(errorString));
        status.setStatus(errorString, false, 3001);
    }
}

void ConvertToDicomdir::anonymizeFile(const QString &sourceFile, const QString &destinationFile, Status &status, bool isLittleEndian)
{
    if (m_DICOMAnonymizer->anonymizeDICOMFile(sourceFile, destinationFile))
    {
        status.setStatus("", true, 0);
    }
    else
    {
        QString statusMessage;
        if (isLittleEndian)
        {
            statusMessage = QString("Unable to anonymize Little Endian Image %1").arg(sourceFile);
        }
        else
        {
            statusMessage = QString("Unable to anonymize file %1 to %2").arg(sourceFile, destinationFile);
        }
        
        status.setStatus(statusMessage, false, 3003);
    }
}

void ConvertToDicomdir::createReadmeTxt()
{
    Settings settings;
    QString readmeFilePath = m_dicomDirPath + "/README.TXT";
    QFile file(readmeFilePath);

    if (file.exists())
    {
        INFO_LOG("Ja s'ha trobat un fitxer readme.txt al DICOMDIR provinent del contingut de la carpeta a copiar");
        
        
        return;
    }

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        return;
    }

    QTextStream out(&file);
    out << "The DICOMDIR has been generated with " << ApplicationNameString << " Version " << DicomViewerVersionString << "\n";
    out << "E-mail contact : " << OrganizationEmailString << "\n";
    out << ApplicationNameString << " is not responsible for DICOMDIR content." << "\n\n";

    if (!settings.getValue(InputOutputSettings::InstitutionName).toString().isEmpty())
    {
        out << "The DICOMDIR has been created by: " << settings.getValue(InputOutputSettings::InstitutionName).toString() << "\n";

        if (!settings.getValue(InputOutputSettings::InstitutionAddress).toString().isEmpty())
        {
            out << settings.getValue(InputOutputSettings::InstitutionAddress).toString() << "\n";
        }
        if (!settings.getValue(InputOutputSettings::InstitutionZipCode).toString().isEmpty())
        {
            out << settings.getValue(InputOutputSettings::InstitutionZipCode).toString() << " - ";
        }
        if (!settings.getValue(InputOutputSettings::InstitutionTown).toString().isEmpty())
        {
            out << settings.getValue(InputOutputSettings::InstitutionTown).toString() << "\n";
        }
        if (!settings.getValue(InputOutputSettings::InstitutionCountry).toString().isEmpty())
        {
            out << settings.getValue(InputOutputSettings::InstitutionCountry).toString() << "\n";
        }
        if (!settings.getValue(InputOutputSettings::InstitutionPhoneNumber).toString().isEmpty())
        {
            out << settings.getValue(InputOutputSettings::InstitutionPhoneNumber).toString() << "\n";
        }
        if (!settings.getValue(InputOutputSettings::InstitutionEmail).toString().isEmpty())
        {
            out << settings.getValue(InputOutputSettings::InstitutionEmail).toString() << "\n";
        }
    }

    file.close();
}

bool ConvertToDicomdir::copyFolderContentToDICOMDIR()
{
    
    QString folderToCopyPath = Settings().getValue(InputOutputSettings::DICOMDIRFolderPathToCopy).toString();
    bool ok = true;

    INFO_LOG("Es copiara al DICOMDIR el contingut de la carpeta " + folderToCopyPath);

    if (!DirectoryUtilities::copyDirectory(folderToCopyPath, m_dicomDirPath))
    {
        ERROR_LOG(QString("No s'ha pogut copiar el visor DICOM %1 al DICOMDIR %2").arg(folderToCopyPath, m_dicomDirPath));
        ok = false;
    }

    return ok;
}

}
