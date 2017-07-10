#include "resetviewtoanatomicalplaneqviewercommand.h"

#include "q2dviewer.h"

namespace dview {

ResetViewToAnatomicalPlaneQViewerCommand::ResetViewToAnatomicalPlaneQViewerCommand(Q2DViewer *viewer, const AnatomicalPlane &anatomicalPlane, QObject *parent)
    : QViewerCommand(parent), m_viewer(viewer), m_anatomicalPlane(anatomicalPlane)
{
}

ResetViewToAnatomicalPlaneQViewerCommand::~ResetViewToAnatomicalPlaneQViewerCommand()
{
}

void ResetViewToAnatomicalPlaneQViewerCommand::execute()
{
    if (m_viewer)
    {
        m_viewer->resetView(m_anatomicalPlane);
    }
}

} 
