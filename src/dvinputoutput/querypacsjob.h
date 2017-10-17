#ifndef DVIEWQQUERYPACSJOB_H
#define DVIEWQQUERYPACSJOB_H

#include <QList>
#include <QHash>

#include "dicommask.h"
#include "pacsjob.h"
#include "pacsrequeststatus.h"

class QString;

namespace dview {

class Patient;
class Study;
class Series;
class Image;
class QueryPacs;

 
                                                                                                  
   
class QueryPacsJob : public PACSJob {
Q_OBJECT
public:
    
    enum QueryLevel { study, series, image };

    
    
    
    QueryPacsJob(PacsDevice parameters, DicomMask mask, QueryLevel queryLevel);
    ~QueryPacsJob();

    
    virtual void run(ThreadWeaver::JobPointer self, ThreadWeaver::Thread *thread);

    
    PACSJob::PACSJobType getPACSJobType();

    
    DicomMask getDicomMask();

    
    QueryLevel getQueryLevel();

    
    
    QList<Patient*> getPatientStudyList();

    
    
    QList<Series*> getSeriesList();

    
    
    QList<Image*> getImageList();

    
    PACSRequestStatus::QueryRequestStatus getStatus();

    
    QString getStatusDescription();

private:
    
    void requestCancelJob();

    
    QString getQueryLevelAsQString();

private:
    DicomMask m_mask;
    QueryPacs *m_queryPacs;
    QueryLevel m_queryLevel;

    PACSRequestStatus::QueryRequestStatus m_queryRequestStatus;
};

}  

#endif
