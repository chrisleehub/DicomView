#ifndef DVIEWVIEWERSLAYOUTTOSYNCACTIONMANAGERADAPTER_H
#define DVIEWVIEWERSLAYOUTTOSYNCACTIONMANAGERADAPTER_H

#include <QObject>

namespace dview {

class ViewersLayout;
class SyncActionManager;
class Q2DViewerWidget;

 
                                                                                                 
  
class ViewersLayoutToSyncActionManagerAdapter : public QObject {
Q_OBJECT
public:
    ViewersLayoutToSyncActionManagerAdapter(ViewersLayout *layout, SyncActionManager *manager, QObject *parent = 0);
    ~ViewersLayoutToSyncActionManagerAdapter();

private slots:
    
    
    void addViewer(Q2DViewerWidget *viewerWidget);
    void updateMasterViewer(Q2DViewerWidget *viewerWidget);
    void removeViewer(Q2DViewerWidget *viewerWidget);

private:
    
    void createConnections();

private:
    
    ViewersLayout *m_layout;
    SyncActionManager *m_manager;
};

} 

#endif
