#ifndef DVIEWDICOMDIRREADER_H
#define DVIEWDICOMDIRREADER_H

#include <QString>
#include <QList>

class DcmDicomDir;
class DcmDirectoryRecord;

namespace dview {

class DicomMask;
class Patient;
class Study;
class Series;
class Image;
class Status;

 
                                                                              
                                                                                                                                                    
                      
   
class DICOMDIRReader {
public:
    DICOMDIRReader();
    ~DICOMDIRReader();

    
    
    
    Status open(const QString &dicomdirFilePath);

    
    
    
    
    Status readStudies(QList<Patient*> &outResultsStudyList, DicomMask studyMask);

    
    
    
    
    Status readSeries (const QString &studyUID, const QString &seriesUID, QList<Series*> &outResultsSeriesList);

    
    
    
    
    Status readImages(const QString &seriesUID, const QString &sopInstanceUID, QList<Image*> &outResultsImageList);

    
    
    QString getDicomdirFilePath();

    
    
    
    
    
    QStringList getFiles(const QString &studyUID);

    
    
    Patient* retrieve(DicomMask maskToRetrieve);

private:
    DcmDicomDir *m_dicomdir;
    QString m_dicomdirAbsolutePath, m_dicomdirFileName;
    bool m_dicomFilesInLowerCase;

    
    bool matchPatientToDicomMask(Patient *patient, DicomMask *mask);

    
    bool matchStudyToDicomMask(Study *study, DicomMask *mask);

    
    
    bool matchDicomMaskToStudyUID(DicomMask *mask, Study *study);

    
    
    bool matchDicomMaskToPatientId(DicomMask *mask, Patient *patient);

    
    bool matchDicomMaskToStudyDate(DicomMask *mask, Study *study);

    
    
    bool matchDicomMaskToPatientName(DicomMask *mask, Patient *patient);

    
    Patient* fillPatient(DcmDirectoryRecord *dcmDirectoryRecordPatient);

    
    Study* fillStudy(DcmDirectoryRecord *dcmDirectoryRecordStudy);

    
    Series* fillSeries(DcmDirectoryRecord *dcmDirectoryRecordSeries);

    
    Image* fillImage(DcmDirectoryRecord *dcmDirectoryRecordImage);

    
    
    
    
    
    QString backSlashToSlash(const QString &original);

    
    
    QString buildImageRelativePath(const QString &relativePath);
};

}

#endif
