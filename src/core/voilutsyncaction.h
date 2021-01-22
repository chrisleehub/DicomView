#ifndef DVIEWVOILUTSYNCACTION_H
#define DVIEWVOILUTSYNCACTION_H

#include "syncaction.h"
#include "voilut.h"

namespace dview {

class Volume;

 
                                                
                                                                       
  
class VoiLutSyncAction : public SyncAction {
public:
    VoiLutSyncAction();
    ~VoiLutSyncAction();

    
    void setVoiLut(const VoiLut &voiLut);
    void setVolume(Volume *volume);
    
    void run(QViewer *viewer);

protected:
    void setupMetaData();
    void setupDefaultSyncCriteria();

protected:
    
    VoiLut m_voiLut;
    Volume *m_volume;
};

} 

#endif
