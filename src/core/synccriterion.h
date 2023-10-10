#ifndef DVIEWSYNCCRITERION_H
#define DVIEWSYNCCRITERION_H

namespace dview {

class QViewer;

 
                                                                                
                                                                             
                                                   
  
class SyncCriterion {
public:
    SyncCriterion();
    virtual ~SyncCriterion();

    
    
    bool isCriterionSatisfied(QViewer *sourceViewer, QViewer *targetViewer);

protected:
    
    virtual bool criterionIsMet(QViewer *sourceViewer, QViewer *targetViewer) = 0;
};

} 

#endif
