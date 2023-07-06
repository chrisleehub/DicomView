#ifndef DVIEWANGLEBETWEENPLANESYNCCRITERIA_H
#define DVIEWANGLEBETWEENPLANESYNCCRITERIA_H

#include "synccriterion.h"

namespace dview {

class Q2DViewer;

 
                                                                      
  
class AngleBetweenPlanesSyncCriterion : public SyncCriterion {
public:
    AngleBetweenPlanesSyncCriterion();
    ~AngleBetweenPlanesSyncCriterion();

protected:
    bool criterionIsMet(QViewer *viewer1, QViewer *viewer2);

private:
    bool criterionIsMet(Q2DViewer *viewer1, Q2DViewer *viewer2);
};

} 

#endif
