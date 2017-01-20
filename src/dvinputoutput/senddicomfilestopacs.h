#ifndef DVIEWSENDDICOMFILESTOPACS_H
#define DVIEWSENDDICOMFILESTOPACS_H

#include <QList>
#include <QObject>
#include <ofcond.h>

#include "pacsdevice.h"
#include "pacsrequeststatus.h"
#include "dimsecservice.h"

class DcmDataset;

struct T_DIMSE_C_StoreRSP;
struct T_ASC_Association;

namespace dview {

class Image;
class PACSConnection;

class SendDICOMFilesToPACS : public QObject, public DIMSECService {
Q_OBJECT
public:
    SendDICOMFilesToPACS(PacsDevice pacsDevice);

    
    PacsDevice getPacs();

    
    
    
    PACSRequestStatus::SendRequestStatus send(QList<Image*> imageListToSend);

    
    
    void requestCancel();

    
    int getNumberOfDICOMFilesSentSuccesfully();

    
    int getNumberOfDICOMFilesSentFailed();

    
    
    int getNumberOfDICOMFilesSentWarning();

signals:
   
    void DICOMFileSent(Image *image, int numberOfDICOMFilesSent);

protected:

    
    int m_numberOfDICOMFilesSentSuccessfully;

private:

    
    virtual PACSConnection* createPACSConnection(const PacsDevice &pacsDevice) const;

    
    void removeDuplicateFiles(QList<Image*> &imageList) const;

    
    void initialitzeDICOMFilesCounters(int numberOfDICOMFilesToSend);

    
    void processResponseFromStoreSCP(unsigned int dimseStatusCode, QString filePathDicomObjectStoredFailed);

    
    virtual bool storeSCU(T_ASC_Association *association, QString filePathToStore);

    
    PACSRequestStatus::SendRequestStatus getStatusStoreSCU();

private:

    
    int m_numberOfDICOMFilesSentWithWarning;
    
    int m_numberOfDICOMFilesToSend;
    PacsDevice m_pacs;
    bool m_abortIsRequested;
    OFCondition m_lastOFCondition;

};

}

#endif
