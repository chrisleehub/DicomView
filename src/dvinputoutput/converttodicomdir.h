#ifndef DVIEWCONVERTTODICOMDIR_H
#define DVIEWCONVERTTODICOMDIR_H

#include <QObject>
#include <QStringList>

#include "createdicomdir.h"


class QProgressDialog;

namespace dview {


class Status;
class Study;
class Series;
class Image;
class DICOMAnonymizer;

 
                                                                               
                                                                                                                                                
                                                                                                 
                                       
                                                                                         
                                               
   
class ConvertToDicomdir : public QObject {
Q_OBJECT
public:
    ConvertToDicomdir();

    
    
    
    void setAnonymizeDICOMDIR(bool anonymizeDICOMDIR, QString patientNameAnonymized = "");

    
    
    
    void addStudy (const QString &studyUID);

    
    
    
    
    
    
    Status convert(const QString &dicomdirPath, CreateDicomdir::recordDeviceDicomDir selectedDevice, bool copyFolderContent);

    
    
    
    void createReadmeTxt();

    
    
    void setConvertDicomdirImagesToLittleEndian(bool convertDicomdirImagesToLittleEndian);
    bool getConvertDicomdirImagesToLittleEndian();

    
    
    
    bool AreValidRequirementsOfFolderContentToCopyToDICOMDIR(QString path);

private:
    
    
    
    struct StudyToConvert
        {
            QString patientId;
            QString studyUID;
        };

    
    
    
    
    Status createDicomdir(const QString &dicomdirPath, CreateDicomdir::recordDeviceDicomDir selectedDevice);

    
    Status copyStudiesToDicomdirPath(QList<Study*> studyList);

    
    
    
    Status copyStudyToDicomdirPath(Study *study);

    
    
    
    Status copySeriesToDicomdirPath(Series *series);

    
    Status copyImages(QList<Image*> images);
    
    
    
    
    Status copyImageToDicomdirPath(Image *image);

    
    QString getDICOMDIROutputFilenamePrefix() const;

    
    QString getCurrentItemOutputPath();
    
    
    void copyFileToDICOMDIRDestination(const QString &sourceFile, const QString &destinationFile, Status &status);

    
    
    void anonymizeFile(const QString &sourceFile, const QString &destinationFile, Status &status, bool isLittleEndian);
    
    
    bool copyFolderContentToDICOMDIR();

private:
    QList<StudyToConvert> m_studiesToConvert;
    QProgressDialog *m_progress;
    bool m_convertDicomdirImagesToLittleEndian;

    QString m_dicomDirPath;
    QString m_dicomDirStudyPath;
    QString m_dicomDirSeriesPath;
    QString m_oldPatientId;
    QString m_dicomdirPatientPath;

    QStringList m_patientDirectories;

    int m_patient;
    int m_study;
    int m_series;
    
    int m_currentItemNumber;

    
    DICOMAnonymizer *m_DICOMAnonymizer;
    bool m_anonymizeDICOMDIR;
    QString m_patientNameAnonymized;
};

}

#endif
