#ifndef DVIEWSENDDICOMFILESTOPACSJOB_H
#define DVIEWSENDDICOMFILESTOPACSJOB_H

#include <QObject>

#include "pacsjob.h"
#include "pacsdevice.h"
#include "pacsrequeststatus.h"

namespace dview {

class Study;
class Image;
class SendDICOMFilesToPACS;

 
                                                  
   
class SendDICOMFilesToPACSJob : public PACSJob {
Q_OBJECT
public:
    
    SendDICOMFilesToPACSJob(PacsDevice pacsDevice, QList<Image*>);
    ~SendDICOMFilesToPACSJob();

    
    PACSJob::PACSJobType getPACSJobType();

    
    virtual void run(ThreadWeaver::JobPointer self, ThreadWeaver::Thread *thread);

    
    PACSRequestStatus::SendRequestStatus getStatus();

    
    
    QString getStatusDescription();

    
    QList<Image*> getFilesToSend();

    
    Study* getStudyOfDICOMFilesToSend();

signals:
    
    void DICOMFileSent(PACSJobPointer pacsJob, int numberOfDICOMFilesSent);

    
    void DICOMSeriesSent(PACSJobPointer pacsJob, int numberOfSeriesSent);

private:
    
    void requestCancelJob();

private slots:
    
    void DICOMFileSent(Image *imageSent, int numberOfDICOMFilesSent);

private:
    QList<Image*> m_imagesToSend;
    PACSRequestStatus::SendRequestStatus m_sendRequestStatus;
    SendDICOMFilesToPACS *m_sendDICOMFilesToPACS;
    int m_numberOfSeriesSent;
    QString m_lastDICOMFileSeriesInstanceUID;
};

};

#endif
