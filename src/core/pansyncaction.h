#ifndef UDPANSYNCACTION_H
#define UDPANSYNCACTION_H

#include "syncaction.h"

namespace dview {

 
                                                   
                                                                                   
  
class PanSyncAction : public SyncAction {
public:
    PanSyncAction();
    ~PanSyncAction();

    
    void setMotionVector(double vector[3]);
    
    void run(QViewer *viewer);

protected:
    void setupMetaData();
    void setupDefaultSyncCriteria();

protected:
    
    double m_motionVector[3];
};

} 

#endif
