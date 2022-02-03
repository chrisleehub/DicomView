#ifndef DVIEWQPOPURISREQUESTSCREEN_H
#define DVIEWQPOPURISREQUESTSCREEN_H

#include "qnotificationpopup.h"

#include "pacsjob.h"

namespace dview {

class RetrieveDICOMFilesFromPACSJob;
class Patient;
class Study;

 
                                                                                                    
   
class QPopUpRISRequestsScreen : public QNotificationPopup {
Q_OBJECT
public:
    
    QPopUpRISRequestsScreen(QWidget *parent = 0);

    
    ~QPopUpRISRequestsScreen();

    
    void queryStudiesByAccessionNumberStarted();

    
    void addStudyToRetrieveFromPACSByAccessionNumber(PACSJobPointer retrieveDICOMFilesFromPACSJob);

    
    
    
    void addStudyRetrievedFromDatabaseByAccessionNumber(Study *study);

    
    void showNotStudiesFoundMessage();

    
    
    void setTimeOutToHidePopUpAfterStudiesHaveBeenRetrieved(int timeOutms);

private slots:
    
    void retrieveDICOMFilesFromPACSJobFinished(PACSJobPointer pacsJob);

    
    void retrieveDICOMFilesFromPACSJobCancelled(PACSJobPointer pacsJob);

private:
    
    void refreshScreenRetrieveStatus(Study *study);

    
    void showRetrieveFinished();

private:
    QList<int> m_pacsJobIDOfStudiesToRetrieve;
    int m_numberOfStudiesRetrieved;
    int m_numberOfStudiesFailedToRetrieve;

    
    int m_numberOfStudiesToRetrieve;
};

};

#endif
