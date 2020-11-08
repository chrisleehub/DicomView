#ifndef DVIEW_FRAMEOFREFERENCESYNCCRITERION_H
#define DVIEW_FRAMEOFREFERENCESYNCCRITERION_H

#include "synccriterion.h"

namespace dview {

class QViewer;

 
                                                         
  
class FrameOfReferenceSyncCriterion : public SyncCriterion
{
public:
    FrameOfReferenceSyncCriterion();

protected:
    bool criterionIsMet(QViewer *viewer1, QViewer *viewer2);
};

} 

#endif 
