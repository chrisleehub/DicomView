#include "dicomdirimporter.h"

#include <QDir>
#include <QFile>
#include <QString>
#include <QThread>

#include "status.h"
#include "study.h"
#include "series.h"
#include "image.h"
#include "dicommask.h"
#include "logging.h"
#include "patientfiller.h"
#include "dicomtagreader.h"
#include "localdatabasemanager.h"
#include "localdatabasemanager.h"
#include "directoryutilities.h"
#include "patient.h"

namespace dview {

void DICOMDIRImporter::import(QString dicomdirPath, QString studyUID, QString seriesUID, QString sopInstanceUID)
{
    m_lastError = Ok;
    LocalDatabaseManager localDatabaseManager;
    PatientFiller patientFiller;
    QThread fillersThread;

    
    if (!localDatabaseManager.thereIsAvailableSpaceOnHardDisk())
    {
        if (localDatabaseManager.getLastError() != LocalDatabaseManager::Ok)
        {
            m_lastError = ErrorFreeingSpace;
        }
        else
        {
            m_lastError = NoEnoughSpace;
        }

        return;
    }

    
    Status state = m_readDicomdir.open(QDir::toNativeSeparators(dicomdirPath));

    if (!state.good())
    {
        m_lastError = ErrorOpeningDicomdir;
        return;
    }

    m_qprogressDialog = new QProgressDialog("", "", 0, 0);
    m_qprogressDialog->setModal(true);
    m_qprogressDialog->setCancelButton(0);
    m_qprogressDialog->setValue(1);
    m_qprogressDialog->setMinimumDuration(0);

    patientFiller.moveToThread(&fillersThread);

    
    createConnections(&patientFiller, &localDatabaseManager, &fillersThread);

    fillersThread.start();

    importStudy(studyUID, seriesUID, sopInstanceUID);

    if (getLastError() == Ok)
    {
        emit importFinished();
    }
    else
    {
        emit importAborted();
    }

    
    fillersThread.wait();

    
    if (getLastError() != Ok)
    {
        
        deleteFailedImportedStudy(studyUID);
    }
    else
    {
        
        if (localDatabaseManager.getLastError() == LocalDatabaseManager::Ok)
        {
            INFO_LOG("Estudi " + studyUID + " importat");
            m_lastError = Ok;
        }
        else
        {
            if (localDatabaseManager.getLastError() == LocalDatabaseManager::PatientInconsistent)
            {
                
                m_lastError = PatientInconsistent;
            }
            else
            {
                m_lastError = DatabaseError;
            }

            
            deleteFailedImportedStudy(studyUID);
        }
    }

    m_qprogressDialog->close();
}

void DICOMDIRImporter::importStudy(QString studyUID, QString seriesUID, QString sopInstanceUID)
{
    DicomMask mask;
    QList<Patient*> patientStudyListToImport;
    QString studyPath = LocalDatabaseManager::getCachePath() + studyUID + "/";;

    QDir().mkdir(studyPath);

    mask.setStudyInstanceUID(studyUID);

    m_readDicomdir.readStudies(patientStudyListToImport, mask);

    
    if (!patientStudyListToImport.isEmpty())
    {
        QList<Series*> seriesListToImport;

        m_qprogressDialog->setLabelText(getDescriptionForQProgressDialog(studyUID, seriesUID, sopInstanceUID));

        m_readDicomdir.readSeries(studyUID, seriesUID, seriesListToImport);

        if (seriesListToImport.isEmpty())
        {
            ERROR_LOG("No s'han trobat series per l'estudi");
            m_lastError = DicomdirInconsistent;
            return;
        }

        foreach (Series *seriesToImport, seriesListToImport)
        {
            importSeries(studyUID, seriesToImport->getInstanceUID(), sopInstanceUID);
            if (getLastError() != Ok)
            {
                break;
            }
        }
    }
    else
    {
        ERROR_LOG("No s'ha trobat estudi per importar");
        m_lastError = DicomdirInconsistent;
    }
}

void DICOMDIRImporter::importSeries(QString studyUID, QString seriesUID, QString sopInstanceUID)
{
    QList<Image*> imageListToImport;
    QString seriesPath = LocalDatabaseManager::getCachePath() + studyUID + "/" + seriesUID;

    QDir().mkdir(seriesPath);

    m_readDicomdir.readImages(seriesUID, sopInstanceUID, imageListToImport);

    if (imageListToImport.isEmpty())
    {
        ERROR_LOG("No s'han trobat imatges per la serie");
        m_lastError = DicomdirInconsistent;
        return;
    }

    foreach (Image *imageToImport, imageListToImport)
    {
        importImage(imageToImport, seriesPath);
        if (getLastError() != Ok)
        {
            break;
        }
    }
}

void DICOMDIRImporter::importImage(Image *image, QString pathToImportImage)
{
    QString cacheImagePath, dicomdirImagePath = getDicomdirImagePath(image);

    if (dicomdirImagePath.length() == 0)
    {
        m_lastError = DicomdirInconsistent;
        return;
    }

    cacheImagePath = pathToImportImage + "/" + image->getSOPInstanceUID();

    if (!copyDicomdirImageToLocal(dicomdirImagePath, cacheImagePath))
    {
        
        if (QFile::exists(cacheImagePath))
        {
            
            if (QFile::remove(cacheImagePath))
            {
                
                if (!copyDicomdirImageToLocal(dicomdirImagePath, cacheImagePath))
                {
                    ERROR_LOG("El fitxer: <" + dicomdirImagePath + "> no s'ha pogut copiar a <" + cacheImagePath +
                              ">, el fitxer ja existia al destí, s'ha esborrat amb èxit, però alhora de copiar-lo ha fallat l'operació");
                    m_lastError = ErrorCopyingFiles;
                }
            }
            else
            {
                ERROR_LOG("El fitxer: <" + dicomdirImagePath + "> no s'ha pogut copiar a <" + cacheImagePath + ">, ja que el fitxer ja existeix al destí, " +
                          "s'ha intentat esborrar el fitxer local però ha fallat, podria ser que no tinguis permisos d'escriptura al direcctori destí");
                m_lastError = ErrorCopyingFiles;
            }
        }
        else
        {
            ERROR_LOG("El fitxer: <" + dicomdirImagePath + "> no s'ha pogut copiar a <" + cacheImagePath +
                      ">, podria ser que no tinguis permisos en el directori destí");
            m_lastError = ErrorCopyingFiles;
        }
    }
}

bool DICOMDIRImporter::copyDicomdirImageToLocal(QString dicomdirImagePath, QString localImagePath)
{
    if (QFile::copy(dicomdirImagePath, localImagePath))
    {
        
        if (!QFile::setPermissions(localImagePath, QFile::WriteOwner | QFile::ReadOwner | QFile::ReadGroup | QFile::ReadOther))
        {
                WARN_LOG("No hem pogut canviar els permisos de lectura/escriptura pel fitxer importat [" + localImagePath + "]");
        }
        
        DICOMTagReader *dicomTagReader = new DICOMTagReader(localImagePath);
        emit imageImportedToDisk(dicomTagReader);

        m_qprogressDialog->setValue(m_qprogressDialog->value() + 1);

        return true;
    }
    else
    {
        return false;
    }
}

QString DICOMDIRImporter::getDicomdirImagePath(Image *image)
{
    
    if (QFile::exists(image->getPath()))
    {
        return image->getPath();
    }
    else if (QFile::exists(image->getPath().toLower()))
    {
        
        
        
        return image->getPath().toLower();
    }
    else
    {
        ERROR_LOG("DICOMDIR inconsistent: La imatge [" + image->getPath() + "] no existeix");
        return "";
    }

}

void DICOMDIRImporter::createConnections(PatientFiller *patientFiller, LocalDatabaseManager *localDatabaseManager, QThread *fillersThread)
{
    
    connect(this, &DICOMDIRImporter::imageImportedToDisk, patientFiller, &PatientFiller::processDICOMFile);
    connect(this, &DICOMDIRImporter::importFinished, patientFiller, &PatientFiller::finishFilesProcessing);

    
    
    
    connect(patientFiller, SIGNAL(patientProcessed(Patient*)), localDatabaseManager, SLOT(save(Patient*)), Qt::DirectConnection);

    
    connect(patientFiller, SIGNAL(patientProcessed(Patient*)), fillersThread, SLOT(quit()), Qt::DirectConnection);

    
    connect(this, SIGNAL(importAborted()), fillersThread, SLOT(quit()), Qt::DirectConnection);
}

void DICOMDIRImporter::deleteFailedImportedStudy(QString studyInstanceUID)
{
    DirectoryUtilities delDirectory;
    LocalDatabaseManager localDatabaseManager;

    INFO_LOG("S'esborrarà de la caché les imatges importades de l'estudi " + studyInstanceUID + " ja que la seva importació ha fallat");
    delDirectory.deleteDirectory(localDatabaseManager.getStudyPath(studyInstanceUID), true);
}

DICOMDIRImporter::DICOMDIRImporterError DICOMDIRImporter::getLastError()
{
    return m_lastError;
}

QString DICOMDIRImporter::getDescriptionForQProgressDialog(QString studyInstanceUID, QString seriesInstanceUID, QString SOPInstanceUID)
{
    QList<Patient*> patientToImport;
    QList<Series*> seriesToImport;
    QList<Image*> imageToImport;
    QString description;

    if (!SOPInstanceUID.isEmpty() && !seriesInstanceUID.isEmpty() && studyInstanceUID.isEmpty())
    {
        m_readDicomdir.readImages(seriesInstanceUID, SOPInstanceUID, imageToImport);
    }

    if (!seriesInstanceUID.isEmpty() && !studyInstanceUID.isEmpty())
    {
        m_readDicomdir.readSeries(studyInstanceUID, seriesInstanceUID, seriesToImport);
    }

    if (!studyInstanceUID.isEmpty())
    {
        DicomMask dicomMask;
        dicomMask.setStudyInstanceUID(studyInstanceUID);

        m_readDicomdir.readStudies(patientToImport, dicomMask);
    }

    if (imageToImport.count() == 1 && seriesToImport.count() == 1 && patientToImport.count() == 1)
    {
        description = tr("Importing image %1 of series %2 from study %3, %4").arg(imageToImport.at(0)->getInstanceNumber(), seriesToImport.at(0)->getSeriesNumber(),
                                                                                  patientToImport.at(0)->getStudies().at(0)->getID());
    }
    else if (seriesToImport.count() == 1 && patientToImport.count() == 1)
    {
        description = tr("Importing series %1 of study %2, %3").arg(seriesToImport.at(0)->getSeriesNumber(), patientToImport.at(0)->getStudies().at(0)->getID(),
                                                                    patientToImport.at(0)->getFullName());
    }
    else if (patientToImport.count() == 1)
    {
        description = tr("Importing study %1, %2").arg(patientToImport.at(0)->getStudies().at(0)->getID(), patientToImport.at(0)->getFullName());
    }
    else
    {
        
        description = tr("Importing images from DICOMDIR");
    }

    qDeleteAll(imageToImport);
    qDeleteAll(seriesToImport);
    foreach(Patient *patient, patientToImport)
    {
        qDeleteAll(patient->getStudies());
    }

    qDeleteAll(patientToImport);

    return description;
}

}
