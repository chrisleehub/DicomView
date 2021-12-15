#ifndef DVIEWSYNCACTIONMANAGER_H
#define DVIEWSYNCACTIONMANAGER_H

#include <QObject>
#include <QList>
#include <QMultiHash>

namespace dview {

class QViewer;
class SignalToSyncActionMapper;
class SyncAction;
class SyncCriterion;
class SyncActionsConfiguration;

 
                                                      
                                                                                           
                                                                          
                                                                                                
                                                                                           
  
class SyncActionManager : public QObject {
Q_OBJECT
public:
    SyncActionManager(SyncActionsConfiguration *configuration, QObject *parent = 0);
    ~SyncActionManager();

    
    void addSyncedViewer(QViewer *viewer);

    
    void removeSyncedViewer(QViewer *viewer);

    
    void setMasterViewer(QViewer *viewer);
    
    
    void clearSyncedViewersSet();

    
    void setSyncActionsConfiguration(SyncActionsConfiguration *configuration);

    
    SyncActionsConfiguration* getSyncActionsConfiguration();

    
    bool isEnabled() const;

public slots:
    
    
    
    void enable(bool enable);

    
    void synchronize();

private:
    
    void setupSignalMappers();
    
    
    void setupSyncActionsConfiguration(SyncActionsConfiguration *configuration);
    
    
    void updateMasterViewerMappers();

    
    bool isSyncActionApplicable(SyncAction *syncAction, QViewer *viewer);

    
    bool areAllCriteriaSatisfied(QList<SyncCriterion*> criteria, QViewer *viewer);

    
    void synchronizeAll();

    
    void synchronizeAllWithExceptions(QSet<QViewer*> excludedViewers);

private slots:
    
    void applySyncAction(SyncAction *syncAction);

    
    void synchronizeAllViewersButSender();

private:
    
    QList<QViewer*> m_syncedViewersList;
    
    
    QList<SignalToSyncActionMapper*> m_registeredSignalMappers;
    
    
    QViewer *m_masterViewer;

    
    
    SyncActionsConfiguration *m_syncActionsConfiguration;

    
    bool m_enabled;

    
    QMultiHash<QString, QViewer*> m_syncActionsAppliedPerViewer;
    bool m_synchronizingAll;
};

} 

#endif
