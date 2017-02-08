#ifndef DVIEWSYNCACTIONSCONFIGURATION_H
#define DVIEWSYNCACTIONSCONFIGURATION_H

#include <QSet>
#include <QMultiMap>

namespace dview {

class SyncActionMetaData;
class SyncAction;
class SyncCriterion;

 
                                                                                          
  
class SyncActionsConfiguration {
public:
    SyncActionsConfiguration();
    ~SyncActionsConfiguration();

    
    void enableSyncAction(const SyncActionMetaData &syncActionMetaData, bool enable = true);
    
    
    bool isSyncActionEnabled(const SyncActionMetaData &syncActionMetaData);

    
    QList<SyncActionMetaData> getEnabledSyncActions() const;

    
    
    QList<SyncCriterion*> getSyncCriteria(SyncAction *syncAction);

    
    void addSyncCriterion(const SyncActionMetaData &syncActionMetaData, SyncCriterion *criterion);
    
    
    void removeSyncCriteria(const SyncActionMetaData &syncActionMetaData);

private:
    
    void cleanupConfiguredSyncCriteria();

private:
    
    QMap<QString, SyncActionMetaData> m_enabledSyncActions;

    
    
    QMultiMap<SyncActionMetaData, SyncCriterion*> m_configuredSyncCriteria;
};

} 

#endif
