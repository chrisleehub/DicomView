#include "zoomtool.h"
#include "qviewer.h"
#include "logging.h"

#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkCommand.h>

namespace dview {

ZoomTool::ZoomTool(QViewer *viewer, QObject *parent)
 : Tool(viewer, parent)
{
    m_state = None;
    m_toolName = "ZoomTool";
    
    Q_ASSERT(m_viewer);
}

ZoomTool::~ZoomTool()
{
    m_viewer->unsetCursor();
}

void ZoomTool::handleEvent(unsigned long eventID)
{
    switch (eventID)
    {
        case vtkCommand::LeftButtonPressEvent:
            this->startZoom();
        break;

        case vtkCommand::MouseMoveEvent:
            this->doZoom();
        break;

        case vtkCommand::LeftButtonReleaseEvent:
            this->endZoom();
        break;

        default:
        break;
    }
}

void ZoomTool::startZoom()
{
    m_state = Zooming;
    m_zoomCenter = m_viewer->getEventPosition();
    m_viewer->getInteractor()->GetRenderWindow()->SetDesiredUpdateRate(m_viewer->getInteractor()->GetDesiredUpdateRate());
}

void ZoomTool::doZoom()
{
    if (m_state == Zooming)
    {
        constexpr double MotionFactor = 10.0;
        m_viewer->setCursor(QCursor(QPixmap(":/images/cursors/zoom.svg")));
        int dy = m_viewer->getEventPosition().y() - m_viewer->getLastEventPosition().y();
        double dyf = MotionFactor * dy / (m_viewer->height() / 2);
        m_viewer->zoom(pow(1.1, dyf), m_zoomCenter);
    }
}

void ZoomTool::endZoom()
{
    if (m_state == Zooming)
    {
        m_viewer->unsetCursor();
        m_state = None;
        m_viewer->getInteractor()->GetRenderWindow()->SetDesiredUpdateRate(m_viewer->getInteractor()->GetStillUpdateRate());
        m_viewer->render();
    }
}

}
