#ifndef UDZOOMFACTORSYNCACTION_H
#define UDZOOMFACTORSYNCACTION_H

#include "syncaction.h"

#include <QPoint>

namespace dview {

 
                                                    
                                                                               
  
class ZoomFactorSyncAction : public SyncAction {
public:
    ZoomFactorSyncAction();
    ~ZoomFactorSyncAction();

    
    void setZoomFactor(double factor);
    
    void setZoomCenter(QPoint zoomCenter);
    
    void run(QViewer *viewer);

protected:
    void setupMetaData();
    void setupDefaultSyncCriteria();

protected:
    
    double m_zoomFactor;
    
    QPoint m_zoomCenter;
};

} 

#endif
