#ifndef DVIEW_MAININPUTSYNCCRITERION_H
#define DVIEW_MAININPUTSYNCCRITERION_H

#include "synccriterion.h"

namespace dview {

 
                                                                                                                                                               
  
class MainInputSyncCriterion : public SyncCriterion {
protected:
    bool criterionIsMet(QViewer *sourceViewer, QViewer *targetViewer) override;
};

}

#endif
