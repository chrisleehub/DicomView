#ifndef DVIEWIMAGEORIENTATIONSYNCACTION_H
#define DVIEWIMAGEORIENTATIONSYNCACTION_H

#include "syncaction.h"
#include "patientorientation.h"

namespace dview {

 
                                                            
                                                                                             
  
class ImageOrientationSyncAction : public SyncAction {
public:
    ImageOrientationSyncAction();
    ~ImageOrientationSyncAction();

    
    void setImageOrientation(const PatientOrientation &orientation);
    
    void run(QViewer *viewer);

protected:
    void setupMetaData();
    void setupDefaultSyncCriteria();

protected:
    
    PatientOrientation m_orientation;
};

} 

#endif
