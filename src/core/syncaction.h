#ifndef DVIEWSYNCACTION_H
#define DVIEWSYNCACTION_H

#include "syncactionmetadata.h"

#include <QList>

namespace dview {

class QViewer;
class SyncCriterion;

 
                                                                                                   
                                                                                                       
  
class SyncAction {
public:
    SyncAction();
    virtual ~SyncAction();

    
    
    virtual void run(QViewer *viewer) = 0;

    
    SyncActionMetaData getMetaData();

    
    QList<SyncCriterion*> getDefaultSyncCriteria();

protected:
    
    virtual void setupMetaData() = 0;

    
    virtual void setupDefaultSyncCriteria() = 0;

protected:
    
    SyncActionMetaData m_metaData;

    
    QList<SyncCriterion*> m_defaultSyncCriteria;
};

} 

#endif
