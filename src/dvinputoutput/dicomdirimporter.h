#ifndef DVIEWDICOMDIRIMPORTER_H
#define DVIEWDICOMDIRIMPORTER_H

#include <QObject>

#include "dicomdirreader.h"
#include <QProgressDialog>

class QString;
class QThread;

namespace dview {

class Image;
class DICOMTagReader;
class PatientFiller;
class LocalDatabaseManager;

 
                                                                         
                                                                         
                                                          
   
class DICOMDIRImporter : public QObject {
Q_OBJECT

public:
    enum DICOMDIRImporterError { Ok, DatabaseError, NoEnoughSpace, ErrorFreeingSpace, ErrorCopyingFiles, PatientInconsistent,
                                 ErrorOpeningDicomdir, DicomdirInconsistent };

    
    void import(QString dicomdirPath, QString studyUID, QString seriesUID, QString imageUID);

    
    DICOMDIRImporterError getLastError();

signals:
    
    void imageImportedToDisk(DICOMTagReader *dicomTagReader);

    void importFinished();
    void importAborted();

private:
    DICOMDIRReader m_readDicomdir;
    DICOMDIRImporterError m_lastError;
    QProgressDialog *m_qprogressDialog;

    
    void createConnections(PatientFiller *patientFiller, LocalDatabaseManager *localDatabaseManager, QThread *fillersThread);

    void importStudy(QString studyUID, QString seriesUID, QString sopInstanceUID);

    void importSeries(QString studyUID, QString seriesUID, QString sopInstanceUID);

    void importImage(Image *imageToImport, QString pathToImportImage);

    
    void deleteFailedImportedStudy(QString studyInstanceUID);

    
    bool copyDicomdirImageToLocal(QString dicomdirImagePath, QString localImagePath);

    
    
    QString getDicomdirImagePath(Image *imageToImport);

    QString getDescriptionForQProgressDialog(QString studyInstanceUID, QString seriesInstanceUID, QString SOPInstanceUID);

};

}
#endif
