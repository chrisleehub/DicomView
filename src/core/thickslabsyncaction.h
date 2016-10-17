#ifndef THICKSLABSYNCACTION_H
#define THICKSLABSYNCACTION_H

#include "syncaction.h"

#include "volumedisplayunit.h"

namespace dview {

class Volume;

 
                                                              
  
class ThickSlabSyncAction : public SyncAction {

public:
    ThickSlabSyncAction();
    virtual ~ThickSlabSyncAction();

    
    void setSlabProjectionMode(VolumeDisplayUnit::SlabProjectionMode slabProjectionMode);

    
    void setSlabThickness(double slabThickness);

    
    void setVolume(Volume *volume);

    
    virtual void run(QViewer *viewer);

protected:
    
    virtual void setupMetaData();

    
    virtual void setupDefaultSyncCriteria();

private:
    
    VolumeDisplayUnit::SlabProjectionMode m_slabProjectionMode;

    
    double m_slabThickness;

    
    Volume *m_volume;

};

}

#endif
