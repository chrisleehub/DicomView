#include "circletool.h"

#include "drawer.h"
#include "drawercrosshair.h"
#include "drawerpolygon.h"
#include "mathtools.h"
#include "q2dviewer.h"

#include <cmath>

#include <vtkCommand.h>
#include <vtkRenderWindowInteractor.h>

namespace dview {

CircleTool::CircleTool(QViewer *viewer, QObject *parent)
 : Tool(viewer, parent)
{
    m_toolName = "CircleTool";
    m_2DViewer = Q2DViewer::castFromQViewer(viewer);

    connect(m_2DViewer, SIGNAL(volumeChanged(Volume*)), SLOT(initialize()));

    initialize();
}

CircleTool::~CircleTool()
{
    initialize();
}

void CircleTool::handleEvent(unsigned long eventId)
{
    if (!m_2DViewer || !m_2DViewer->hasInput())
    {
        return;
    }

    switch (eventId)
    {
        case vtkCommand::LeftButtonPressEvent:
            if (!m_isDrawing)
            {
                startDrawing();
            }
            break;
        case vtkCommand::MouseMoveEvent:
            if (m_isDrawing)
            {
                updateCircle();
            }
            break;
        case vtkCommand::LeftButtonReleaseEvent:
            if (m_isDrawing)
            {
                endDrawing();
            }
            break;
        case vtkCommand::KeyPressEvent:
            int keyCode = m_2DViewer->getInteractor()->GetKeyCode();
            if (keyCode == 27 && m_isDrawing)  
            {
                abortDrawing();
            }
            break;
    }
}

void CircleTool::startDrawing()
{
    Q_ASSERT(!m_isDrawing);

    m_isDrawing = true;
    
    double startPoint[3];
    m_2DViewer->getEventWorldCoordinate(startPoint);
    m_startPoint.x = startPoint[0];
    m_startPoint.y = startPoint[1];
    m_startPoint.z = startPoint[2];
}

void CircleTool::endDrawing()
{
    Q_ASSERT(m_isDrawing);

    
    
    if (m_circle)
    {
        
        m_circle->decreaseReferenceCount();
        
        m_2DViewer->getDrawer()->erasePrimitive(m_circle);
        equalizeDepth();
        m_2DViewer->getDrawer()->draw(m_circle, m_2DViewer->getView(), m_2DViewer->getCurrentSlice());
        
        m_circle = 0;

        
        Vector3 center = getCenter();
        DrawerCrossHair *cross = new DrawerCrossHair();
        cross->setCentrePoint(center.x, center.y, center.z);
        m_2DViewer->getDrawer()->draw(cross, m_2DViewer->getView(), m_2DViewer->getCurrentSlice());
    }

    m_isDrawing = false;
}

void CircleTool::abortDrawing()
{
    Q_ASSERT(m_isDrawing);

    initialize();
}

void CircleTool::updateCircle()
{
    Q_ASSERT(m_isDrawing);

    getEndPoint();

    
    if (!m_circle)
    {
        m_circle = new DrawerPolygon();
        
        m_circle->increaseReferenceCount();
        m_2DViewer->getDrawer()->draw(m_circle);
    }

    
    updatePolygonPoints();
    m_2DViewer->render();
}

void CircleTool::getEndPoint()
{
    double endPoint[3];
    m_2DViewer->getEventWorldCoordinate(endPoint);

    int zIndex = m_2DViewer->getView().getZIndex();
    double startPoint[3] = { m_startPoint.x, m_startPoint.y, m_startPoint.z };
    endPoint[zIndex] = startPoint[zIndex];

    m_endPoint.x = endPoint[0];
    m_endPoint.y = endPoint[1];
    m_endPoint.z = endPoint[2];
}

void CircleTool::updatePolygonPoints()
{
    int xIndex, yIndex, zIndex;
    m_2DViewer->getView().getXYZIndexes(xIndex, yIndex, zIndex);

    Vector3 vCenter = getCenter();
    double center[3] = { vCenter.x, vCenter.y, vCenter.z };
    double a = center[xIndex];
    double b = center[yIndex];
    double radius = (m_startPoint - vCenter).length();

    m_circle->removeVertices();

    const int NumberOfPoints = 360;
    
    for (int i = 0; i < NumberOfPoints; i++)
    {
        double angle = static_cast<double>(i) / NumberOfPoints * 2.0 * MathTools::PiNumber;
        double point[3];
        point[xIndex] = a + radius * cos(angle);
        point[yIndex] = b + radius * sin(angle);
        point[zIndex] = center[zIndex];
        m_circle->addVertix(point);
    }

    m_circle->update();
}

Vector3 CircleTool::getCenter() const
{
    return 0.5 * (m_startPoint + m_endPoint);
}

void CircleTool::equalizeDepth()
{
    
    double currentPoint[3];
    m_2DViewer->getEventWorldCoordinate(currentPoint);
    int zIndex = m_2DViewer->getView().getZIndex();
    double z = currentPoint[zIndex];
    
    double startPoint[3] = { m_startPoint.x, m_startPoint.y, m_startPoint.z };
    startPoint[zIndex] = z;
    m_startPoint.x = startPoint[0];
    m_startPoint.y = startPoint[1];
    m_startPoint.z = startPoint[2];

    double endPoint[3] = { m_endPoint.x, m_endPoint.y, m_endPoint.z };
    endPoint[zIndex] = z;
    m_endPoint.x = endPoint[0];
    m_endPoint.y = endPoint[1];
    m_endPoint.z = endPoint[2];

    updatePolygonPoints();
}

void CircleTool::initialize()
{
    
    if (m_circle)
    {
        m_circle->decreaseReferenceCount();
        delete m_circle;
    }

    m_circle = 0;
    m_isDrawing = false;
}

}
