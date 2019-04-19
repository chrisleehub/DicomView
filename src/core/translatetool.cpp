#include "translatetool.h"
#include "qviewer.h"
#include "logging.h"

#include <vtkInteractorStyle.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkCamera.h>
#include <vtkCommand.h>

namespace dview {

TranslateTool::TranslateTool(QViewer *viewer, QObject *parent)
 : Tool(viewer, parent)
{
    m_state = None;
    m_toolName = "TranslateTool";
    
    Q_ASSERT(m_viewer);
}

TranslateTool::~TranslateTool()
{
}

void TranslateTool::handleEvent(unsigned long eventID)
{
    switch (eventID)
    {
        case vtkCommand::MiddleButtonPressEvent:
            this->startTranslate();
            break;

        case vtkCommand::MouseMoveEvent:
            this->doTranslate();
            break;

        case vtkCommand::MiddleButtonReleaseEvent:
            this->endTranslate();
            break;

        default:
            break;
    }
}

void TranslateTool::startTranslate()
{
    m_state = Translating;
    m_viewer->getInteractor()->GetRenderWindow()->SetDesiredUpdateRate(m_viewer->getInteractor()->GetDesiredUpdateRate());
}

void TranslateTool::doTranslate()
{
    if (m_state == Translating)
    {
        m_viewer->setCursor(QCursor(QPixmap(":/images/cursors/pan.svg")));
        this->pan();
    }
}

void TranslateTool::pan()
{
    double newPickPoint[4], oldPickPoint[4], motionVector[3];

    m_viewer->getEventWorldCoordinate(newPickPoint);
    m_viewer->getLastEventWorldCoordinate(oldPickPoint);

    
    motionVector[0] = oldPickPoint[0] - newPickPoint[0];
    motionVector[1] = oldPickPoint[1] - newPickPoint[1];
    motionVector[2] = oldPickPoint[2] - newPickPoint[2];
    m_viewer->pan(motionVector);
}

void TranslateTool::endTranslate()
{
    m_viewer->unsetCursor();
    m_state = None;
    m_viewer->getInteractor()->GetRenderWindow()->SetDesiredUpdateRate(m_viewer->getInteractor()->GetStillUpdateRate());
    m_viewer->render();
}

}
