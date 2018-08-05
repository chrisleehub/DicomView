#ifndef DVIEW_ANATOMICALREGIONSYNCCRITERION_H
#define DVIEW_ANATOMICALREGIONSYNCCRITERION_H

#include "synccriterion.h"
#include "anatomicalplane.h"

namespace dview {

class Q2DViewer;




class AnatomicalRegionSyncCriterion : public SyncCriterion
{
public:
    AnatomicalRegionSyncCriterion();
    ~AnatomicalRegionSyncCriterion();

protected:
    bool criterionIsMet(QViewer *viewer1, QViewer *viewer2);

private:
    bool criterionIsMet(Q2DViewer *viewer1, Q2DViewer *viewer2);
    int getYIndex(const AnatomicalPlane &originalPlane, const AnatomicalPlane &currentPlane);
};

} 

#endif 
