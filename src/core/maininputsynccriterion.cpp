#include "maininputsynccriterion.h"

#include "q2dviewer.h"

namespace dview {

bool MainInputSyncCriterion::criterionIsMet(QViewer *sourceViewer, QViewer *targetViewer)
{
    Q2DViewer *viewer2D = Q2DViewer::castFromQViewer(targetViewer);

    if (viewer2D)
    {
        return viewer2D->containsVolume(sourceViewer->getMainInput());
    }
    else
    {
        return sourceViewer->getMainInput() == targetViewer->getMainInput();
    }
}

} 
