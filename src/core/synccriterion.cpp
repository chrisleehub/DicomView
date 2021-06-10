#include "synccriterion.h"

#include "qviewer.h"

namespace dview {

SyncCriterion::SyncCriterion()
{
}

SyncCriterion::~SyncCriterion()
{
}

bool SyncCriterion::isCriterionSatisfied(QViewer *sourceViewer, QViewer *targetViewer)
{
    if (sourceViewer && targetViewer)
    {
        if (!sourceViewer->hasInput() || !targetViewer->hasInput())
        {
            return false;
        }
        else
        {
            return criterionIsMet(sourceViewer, targetViewer);
        }
    }
    else
    {
        return false;
    }
}

} 
