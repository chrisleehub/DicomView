#include "changephaseqviewercommand.h"

#include "q2dviewer.h"

namespace dview {

ChangePhaseQViewerCommand::ChangePhaseQViewerCommand(Q2DViewer *viewer, PhasePosition phase, QObject *parent)
 : QViewerCommand(parent)
{
    m_viewer = viewer;
    m_phasePosition = phase;
    m_customPhaseNumber = 0;
}

ChangePhaseQViewerCommand::ChangePhaseQViewerCommand(Q2DViewer *viewer, int phase, QObject *parent)
 : QViewerCommand(parent)
{
    m_viewer = viewer;
    m_phasePosition = CustomPhase;
    m_customPhaseNumber = phase;
}

void ChangePhaseQViewerCommand::execute()
{
    switch (m_phasePosition)
    {
        case MaximumPhase:
            m_viewer->setPhase(m_viewer->getNumberOfPhases()-1);
            break;
        case MinimumPhase:
            m_viewer->setPhase(0);
            break;
        case MiddlePhase:
            {
                int middlePhase = (m_viewer->getNumberOfPhases() - 1) / 2;
                m_viewer->setPhase(middlePhase);
            }
            break;
        case CustomPhase:
            m_viewer->setPhase(qBound(0, m_customPhaseNumber, m_viewer->getNumberOfPhases() - 1));
            break;
    }
    m_viewer->render();
}

}
