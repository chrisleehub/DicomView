#ifndef DVIEW_ANYINPUTSYNCCRITERION_H
#define DVIEW_ANYINPUTSYNCCRITERION_H

#include "synccriterion.h"

namespace dview {

 
                                                                                                                                                         
  
class AnyInputSyncCriterion : public SyncCriterion
{
protected:
    bool criterionIsMet(QViewer *sourceViewer, QViewer *targetViewer) override;
};

} 

#endif 
