#include "dicomdirreader.h"


#include <dcdicdir.h>
#include <ofstring.h>

#include <osconfig.h>

#include <dcdeftag.h>
#include <QStringList>
#include <QDir>
#include <QFile>

#include "status.h"
#include "patient.h"
#include "study.h"
#include "series.h"
#include "image.h"
#include "dicommask.h"
#include "logging.h"
#include "patientfiller.h"

#include <QTextCodec>

namespace dview {

namespace {


QTextCodec* getTextCodec(DcmDirectoryRecord *directoryRecord)
{
    QTextCodec *codec = 0;

    if (directoryRecord->tagExists(DCM_SpecificCharacterSet))
    {
        OFString value;
        OFCondition status = directoryRecord->findAndGetOFStringArray(DCM_SpecificCharacterSet, value);

        if (status.good())
        {
            codec = QTextCodec::codecForName(value.c_str());
        }
    }

    if (!codec)
    {
        
        codec = QTextCodec::codecForName("ISO 8859-1");
    }

    return codec;
}

}

DICOMDIRReader::DICOMDIRReader()
{
    m_dicomdir = NULL;
}

DICOMDIRReader::~DICOMDIRReader()
{
}

Status DICOMDIRReader::open(const QString &dicomdirFilePath)
{
    Status state;

    
    
    if (m_dicomdir != NULL)
    {
        delete m_dicomdir;
    }

    
    QFileInfo dicomdirFileInfo(dicomdirFilePath);
    m_dicomdirAbsolutePath = dicomdirFileInfo.absolutePath();

    
    
    
    

    
    m_dicomdirFileName = dicomdirFileInfo.fileName();

    
    if (m_dicomdirFileName == m_dicomdirFileName.toUpper())
    {
        m_dicomFilesInLowerCase = false;
    }
    else
    {
        
        
        m_dicomFilesInLowerCase = true;
    }

    m_dicomdir = new DcmDicomDir(qPrintable(QDir::toNativeSeparators(dicomdirFilePath)));

    return state.setStatus(m_dicomdir->error());
}




Status DICOMDIRReader::readStudies(QList<Patient*> &outResultsStudyList, DicomMask studyMask)
{
    Status state;

    if (m_dicomdir == NULL)
    {
        
        return state.setStatus("Error: Not open dicomfile", false, 1302);
    }

    
    DcmDirectoryRecord *root = &(m_dicomdir->getRootRecord());
    
    DcmDirectoryRecord *patientRecord = root->getSub(0);

    
    while (patientRecord != NULL)
    {
        Patient *patient = fillPatient(patientRecord);

        
        if (matchPatientToDicomMask(patient, &studyMask))
        {
            
            DcmDirectoryRecord *studyRecord = patientRecord->getSub(0);

            
            while (studyRecord != NULL)
            {
                Study *study = fillStudy(studyRecord);

                
                if (matchStudyToDicomMask(study, &studyMask))
                {
                    patient->addStudy(study);
                }
                else
                {
                    delete study;
                }

                
                studyRecord = patientRecord->nextSub(studyRecord);
            }

            
            if (patient->getNumberOfStudies() > 0)
            {
                outResultsStudyList.append(patient);
            }
            else
            {
                delete patient;
            }
        }
        else
        {
            delete patient;
        }

        
        patientRecord = root->nextSub(patientRecord);
    }

    return state.setStatus(m_dicomdir->error());
}



Status DICOMDIRReader::readSeries(const QString &studyUID, const QString &seriesUID, QList<Series*> &outResultsSeriesList)
{
    Status state;

    if (m_dicomdir == NULL)
    {
        
        return state.setStatus("Error: Not open dicomfile", false, 1302);
    }

    
    DcmDirectoryRecord *root = &(m_dicomdir->getRootRecord());
    
    DcmDirectoryRecord *patientRecord = root->getSub(0);
    DcmDirectoryRecord *studyRecord;
    OFString text;
    QString studyUIDRecord, seriesPath;
    bool found = false;

    
    while (patientRecord != NULL && !found)
    {
        
        studyRecord = patientRecord->getSub(0);

        while (studyRecord != NULL && !found)
        {
            text.clear();
            studyUIDRecord.clear();
            
            studyRecord->findAndGetOFStringArray(DCM_StudyInstanceUID, text);
            studyUIDRecord = text.c_str();
            
            if (studyUIDRecord == studyUID)
            {
                found = true;
            }
            else
            {
                
                studyRecord = patientRecord->nextSub(studyRecord);
            }
        }

        if (!found)
        {
            
            patientRecord = root->nextSub(patientRecord);
        }
    }

    
    if (found)
    {
        
        DcmDirectoryRecord *seriesRecord = studyRecord->getSub(0);

        while (seriesRecord != NULL)
        {
            Series *series = fillSeries(seriesRecord);

            if (seriesUID.length() == 0 || series->getInstanceUID() == seriesUID)
            {
                outResultsSeriesList.append(series);
            }
            else
            {
                delete series;
            }

            
            seriesRecord = studyRecord->nextSub(seriesRecord);
        }
    }

    return state.setStatus(m_dicomdir->error());
}

Status DICOMDIRReader::readImages(const QString &seriesUID, const QString &sopInstanceUID, QList<Image*> &outResultsImageList)
{
    Status state;

    if (m_dicomdir == NULL)
    {
        
        return state.setStatus("Error: Not open dicomfile", false, 1302);
    }

    
    DcmDirectoryRecord *root = &(m_dicomdir->getRootRecord());
    
    DcmDirectoryRecord *patientRecord = root->getSub(0);
    DcmDirectoryRecord *studyRecord, *seriesRecord;
    OFString text;
    QString studyUIDRecord, seriesUIDRecord, imagePath;
    bool found = false;

    
    while (patientRecord != NULL && !found)
    {
        
        studyRecord = patientRecord->getSub(0);

        
        while (studyRecord != NULL && !found)
        {
            
            seriesRecord = studyRecord->getSub(0);
            
            while (seriesRecord != NULL && !found)
            {
                
                text.clear();
                seriesUIDRecord.clear();
                seriesRecord->findAndGetOFStringArray(DCM_SeriesInstanceUID, text);
                seriesUIDRecord.insert(0, text.c_str());
                
                if (seriesUIDRecord == seriesUID)
                {
                    found = true;
                }
                else
                {
                    
                    seriesRecord = studyRecord->nextSub(seriesRecord);
                }
            }
            
            studyRecord = patientRecord->nextSub(studyRecord);
        }

        if (!found)
        {
            
            patientRecord = root->nextSub(patientRecord);
        }
    }

    
    if (found)
    {
        
        DcmDirectoryRecord *imageRecord = seriesRecord->getSub(0);

        while (imageRecord != NULL)
        {
            
            Image *image = fillImage(imageRecord);

            if (sopInstanceUID.length() == 0 || sopInstanceUID == image->getSOPInstanceUID())
            {
                
                outResultsImageList.append(image);
            }
            else
            {
                delete image;
            }

            
            imageRecord = seriesRecord->nextSub(imageRecord);
        }
    }

    return state.setStatus(m_dicomdir->error());
}

QString DICOMDIRReader::getDicomdirFilePath()
{
    return m_dicomdirAbsolutePath + "/" + m_dicomdirFileName;
}


QStringList DICOMDIRReader::getFiles(const QString &studyUID)
{
    QStringList files;
    Status state;

    if (m_dicomdir == NULL)
    {
        DEBUG_LOG("Error: Not open dicomfile");
        return files;
    }

    
    DcmDirectoryRecord *root = &(m_dicomdir->getRootRecord());
    
    DcmDirectoryRecord *patientRecord = root->getSub(0);
    DcmDirectoryRecord *studyRecord, *seriesRecord, *imageRecord;

    QString studyUIDRecord, seriesUIDRecord, imagePath;
    bool found = false;

    
    while (patientRecord != NULL && !found)
    {
        
        studyRecord = patientRecord->getSub(0);
        
        while (studyRecord != NULL && !found)
        {
            OFString text;
            studyUIDRecord.clear();
            studyRecord->findAndGetOFStringArray(DCM_StudyInstanceUID, text);
            studyUIDRecord = text.c_str();
            
            if (studyUIDRecord == studyUID)
            {
                found = true;
            }
            else
            {
                
                studyRecord = patientRecord->nextSub(studyRecord);
            }
        }
        if (!found)
        {
            
            patientRecord = root->nextSub(patientRecord);
        }
    }

    
    if (found)
    {
        found = false;
        
        seriesRecord = studyRecord->getSub(0);
        
        while (seriesRecord != NULL && !found)
        {
            
            imageRecord = seriesRecord->getSub(0);
            while (imageRecord != NULL)
            {
                OFString text;
                
                
                
                imageRecord->findAndGetOFStringArray(DCM_ReferencedFileID, text);

                files << m_dicomdirAbsolutePath + "/" + buildImageRelativePath(text.c_str());
                
                imageRecord = seriesRecord->nextSub(imageRecord);
            }
            
            seriesRecord = studyRecord->nextSub(seriesRecord);
        }
    }
    else
    {
        DEBUG_LOG("No s'ha trobat cap estudi amb aquest uid: " + studyUID + " al dicomdir");
    }
    return files;
}

Patient* DICOMDIRReader::retrieve(DicomMask maskToRetrieve)
{
    QStringList files = this->getFiles(maskToRetrieve.getStudyInstanceUID());

    PatientFiller patientFiller;

    QList<Patient*> patientsList = patientFiller.processFiles(files);
    if (patientsList.isEmpty())
    {
        return NULL;
    }
    else
    {
        return patientsList.first();
    }
}


bool DICOMDIRReader::matchPatientToDicomMask(Patient *patient, DicomMask *mask)
{
    if (!matchDicomMaskToPatientId(mask, patient))
    {
        return false;
    }

    if (!matchDicomMaskToPatientName(mask, patient))
    {
        return false;
    }

    return true;
}


bool DICOMDIRReader::matchStudyToDicomMask(Study *study, DicomMask *mask)
{
    if (!matchDicomMaskToStudyDate(mask, study))
    {
        return false;
    }

    if (!matchDicomMaskToStudyUID(mask, study))
    {
        return false;
    }

    return true;
}

bool DICOMDIRReader::matchDicomMaskToStudyUID(DicomMask *mask, Study *study)
{
    return mask->getStudyInstanceUID().length() == 0 || mask->getStudyInstanceUID() == study->getInstanceUID();
}

bool DICOMDIRReader::matchDicomMaskToPatientId(DicomMask *mask, Patient *patient)
{
    
    if (mask->getPatientID().length() > 1)
    {
        QString clearedMaskPatientID = mask->getPatientID().remove("*");

        return patient->getID().contains(clearedMaskPatientID, Qt::CaseInsensitive);
    }
    else
    {
        return true;
    }
}

bool DICOMDIRReader::matchDicomMaskToStudyDate(DicomMask *mask, Study *study)
{
    if (mask->getStudyDateMinimum().isValid() && mask->getStudyDateMaximum().isValid())
    {
        return mask->getStudyDateMinimum() <= study->getDate() && mask->getStudyDateMaximum() >= study->getDate();
    }
    else if (mask->getStudyDateMinimum().isValid())
    {
        return mask->getStudyDateMinimum() <= study->getDate();
    }
    else if (mask->getStudyDateMaximum().isValid())
    {
        return mask->getStudyDateMaximum() >= study->getDate();
    }

    return true;
}

bool DICOMDIRReader::matchDicomMaskToPatientName(DicomMask *mask, Patient *patient)
{
    
    if (mask->getPatientName().length() > 1)
    {
        QString clearedPatientNameMask = mask->getPatientName().remove("*");

        return patient->getFullName().contains(clearedPatientNameMask, Qt::CaseInsensitive);
    }
    else
    {
        return true;
    }
}

Patient* DICOMDIRReader::fillPatient(DcmDirectoryRecord *dcmDirectoryRecordPatient)
{
    QTextCodec *codec = getTextCodec(dcmDirectoryRecordPatient);
    OFString tagValue;
    Patient *patient = new Patient();

    
    dcmDirectoryRecordPatient->findAndGetOFStringArray(DCM_PatientName, tagValue);
    patient->setFullName(codec->toUnicode(tagValue.c_str()));
    
    dcmDirectoryRecordPatient->findAndGetOFStringArray(DCM_PatientID, tagValue);
    patient->setID(codec->toUnicode(tagValue.c_str()));

    return patient;
}

Study* DICOMDIRReader::fillStudy(DcmDirectoryRecord *dcmDirectoryRecordStudy)
{
    QTextCodec *codec = getTextCodec(dcmDirectoryRecordStudy);
    OFString tagValue;

    Study *study = new Study();
    
    dcmDirectoryRecordStudy->findAndGetOFStringArray(DCM_StudyID, tagValue);
    study->setID(codec->toUnicode(tagValue.c_str()));

    
    dcmDirectoryRecordStudy->findAndGetOFStringArray(DCM_StudyTime, tagValue);
    study->setTime(tagValue.c_str());

    
    dcmDirectoryRecordStudy->findAndGetOFStringArray(DCM_StudyDate, tagValue);
    study->setDate(tagValue.c_str());

    
    dcmDirectoryRecordStudy->findAndGetOFStringArray(DCM_StudyDescription, tagValue);
    study->setDescription(codec->toUnicode(tagValue.c_str()));

    
    dcmDirectoryRecordStudy->findAndGetOFStringArray(DCM_AccessionNumber, tagValue);
    study->setAccessionNumber(codec->toUnicode(tagValue.c_str()));

    
    dcmDirectoryRecordStudy->findAndGetOFStringArray(DCM_StudyInstanceUID, tagValue);
    study->setInstanceUID(tagValue.c_str());

    return study;
}

Series* DICOMDIRReader::fillSeries(DcmDirectoryRecord *dcmDirectoryRecordSeries)
{
    QTextCodec *codec = getTextCodec(dcmDirectoryRecordSeries);
    OFString tagValue;
    Series *series = new Series;

    dcmDirectoryRecordSeries->findAndGetOFStringArray(DCM_SeriesInstanceUID, tagValue);
    series->setInstanceUID(tagValue.c_str());

    
    dcmDirectoryRecordSeries->findAndGetOFStringArray(DCM_SeriesNumber, tagValue);
    series->setSeriesNumber(tagValue.c_str());

    
    dcmDirectoryRecordSeries->findAndGetOFStringArray(DCM_Modality, tagValue);
    series->setModality(tagValue.c_str());

    
    dcmDirectoryRecordSeries->findAndGetOFStringArray(DCM_ProtocolName, tagValue);
    series->setProtocolName(codec->toUnicode(tagValue.c_str()));

    return series;
}

Image* DICOMDIRReader::fillImage(DcmDirectoryRecord *dcmDirectoryRecordImage)
{
    OFString tagValue;
    Image *image = new Image();

    
    dcmDirectoryRecordImage->findAndGetOFStringArray(DCM_ReferencedSOPInstanceUIDInFile, tagValue);
    image->setSOPInstanceUID(tagValue.c_str());

    
    dcmDirectoryRecordImage->findAndGetOFStringArray(DCM_InstanceNumber, tagValue);
    image->setInstanceNumber(tagValue.c_str());

    
    
    
    dcmDirectoryRecordImage->findAndGetOFStringArray(DCM_ReferencedFileID, tagValue);
    image->setPath(m_dicomdirAbsolutePath + "/" + buildImageRelativePath(tagValue.c_str()));

    return image;
}

QString DICOMDIRReader::backSlashToSlash(const QString &original)
{
    QString ret;

    ret = original;

    while (ret.indexOf("\\") != -1)
    {
        ret.replace(ret.indexOf("\\"), 1, "/");
    }

    return ret;
}

QString DICOMDIRReader::buildImageRelativePath(const QString &imageRelativePath)
{





    if (m_dicomFilesInLowerCase)
    {
        return backSlashToSlash(imageRelativePath).toLower();
    }
    else
    {
        return backSlashToSlash(imageRelativePath);
    }
}

}
