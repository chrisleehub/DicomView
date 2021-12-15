#ifndef RETRIEVEDICOMFILESFROMPACSJOB_H
#define RETRIEVEDICOMFILESFROMPACSJOB_H

#include <QObject>
#include <QSet>

#include "pacsjob.h"
#include "pacsrequeststatus.h"
#include "dicommask.h"

namespace dview {

class Patient;
class Study;
class RetrieveDICOMFilesFromPACS;
class PacsDevice;
class DICOMTagReader;
class DICOMSource;

 
                                                        
   
class RetrieveDICOMFilesFromPACSJob : public PACSJob {
Q_OBJECT
public:
    
    enum RetrievePriorityJob { Low = 0, Medium = 2, High = 3 };

    
    
    
    RetrieveDICOMFilesFromPACSJob(PacsDevice pacsDevice, RetrievePriorityJob, Study *studyToRetrieveDICOMFiles, const QString &seriesInstanceUID = "" , 
        const QString &sopInstanceUID = "");
    ~RetrieveDICOMFilesFromPACSJob();

    
    PACSJob::PACSJobType getPACSJobType();

    
    Study* getStudyToRetrieveDICOMFiles();

    
    virtual void run(ThreadWeaver::JobPointer self, ThreadWeaver::Thread *thread);

    
    PACSRequestStatus::RetrieveRequestStatus getStatus();

    
    
    QString getStatusDescription();

signals:
    
    void DICOMFileRetrieved(PACSJobPointer pacsJob, int numberOfImagesRetrieved);

    
    void DICOMSeriesRetrieved(PACSJobPointer pacsJob, int numberOfSeriesRetrieved);

    
    void DICOMTagReaderReadyForProcess(DICOMTagReader *dicomTagReader);

    
    
    void DICOMFilesRetrieveFinished();

    
    
    
    
    void studyFromCacheWillBeDeleted(const QString &studyInstanceUID);

private slots:
    
    void DICOMFileRetrieved(DICOMTagReader *dicomTagReader, int numberOfImagesRetrieved);

private:
    
    
    int priority() const;

    
    PACSRequestStatus::RetrieveRequestStatus thereIsAvailableSpaceOnHardDisk();

    
    
    
    
    void deleteRetrievedDICOMFilesIfStudyNotExistInDatabase();

    
    void requestCancelJob();

    
    Study* copyBasicStudyInformation(Study *studyToCopy);

    
    DICOMSource getDICOMSourceRetrieveFiles();

private:
    RetrieveDICOMFilesFromPACS *m_retrieveDICOMFilesFromPACS;
    Study *m_studyToRetrieveDICOMFiles;
    QString m_seriesInstanceUIDToRetrieve;
    QString m_SOPInstanceUIDToRetrieve;
    PACSRequestStatus::RetrieveRequestStatus m_retrieveRequestStatus;
    RetrievePriorityJob m_retrievePriorityJob;
    
    
    QSet<QString> m_retrievedSeriesInstanceUIDSet;
};

}

#endif
