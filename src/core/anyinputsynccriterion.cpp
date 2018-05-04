#include "anyinputsynccriterion.h"

#include "q2dviewer.h"

#include <QSet>

namespace dview {

bool AnyInputSyncCriterion::criterionIsMet(QViewer *sourceViewer, QViewer *targetViewer)
{
    QList<Volume*> sourceInputs, targetInputs;
    Q2DViewer *source2D = Q2DViewer::castFromQViewer(sourceViewer);
    Q2DViewer *target2D = Q2DViewer::castFromQViewer(targetViewer);

    if (source2D)
    {
        sourceInputs = source2D->getInputs();
    }
    else
    {
        sourceInputs.append(sourceViewer->getMainInput());
    }

    if (target2D)
    {
        targetInputs = target2D->getInputs();
    }
    else
    {
        targetInputs.append(targetViewer->getMainInput());
    }

    return sourceInputs.toSet().intersects(targetInputs.toSet());
}

} 
