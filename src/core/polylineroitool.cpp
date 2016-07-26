#include "polylineroitool.h"
#include "q2dviewer.h"
#include "logging.h"
#include "drawer.h"
#include "drawerpolygon.h"
#include "drawerpolyline.h"
#include "drawertext.h"
#include "mathtools.h"


#include <vtkRenderWindowInteractor.h>
#include <vtkCommand.h>

namespace dview {

PolylineROITool::PolylineROITool(QViewer *viewer, QObject *parent)
 : ROITool(viewer, parent), m_mainPolyline(0), m_closingPolyline(0)
{
    m_toolName = "PolylineROITool";

    connect(m_2DViewer, SIGNAL(volumeChanged(Volume*)), SLOT(initialize()));
}

PolylineROITool::~PolylineROITool()
{
    deleteTemporalRepresentation();
}

void PolylineROITool::deleteTemporalRepresentation()
{
    
    
    if (!m_mainPolyline.isNull())
    {
        m_mainPolyline->decreaseReferenceCount();
        delete m_mainPolyline;
    }

    if (!m_closingPolyline.isNull())
    {
        m_closingPolyline->decreaseReferenceCount();
        delete m_closingPolyline;
    }

    if (!m_roiPolygon.isNull())
    {
        delete m_roiPolygon;
    }
}

void PolylineROITool::handleEvent(long unsigned eventID)
{
    switch (eventID)
    {
        case vtkCommand::LeftButtonPressEvent:
            handlePointAddition();
            break;

        case vtkCommand::MouseMoveEvent:
            simulateClosingPolyline();
            break;
        case vtkCommand::KeyPressEvent:
            int keyCode = m_2DViewer->getInteractor()->GetKeyCode();
            if (keyCode == 27) 
            {
                deleteTemporalRepresentation();
            }
            break;
    }
}

void PolylineROITool::handlePointAddition()
{
    if (m_2DViewer->hasInput())
    {
        switch (m_2DViewer->getInteractor()->GetRepeatCount())
        {
            
            case 0:
                annotateNewPoint();
                break;
            
            case 1:
                if (m_mainPolyline->getNumberOfPoints() > 2)
                {
                    closeForm();
                }
                break;
        }
    }
}

void PolylineROITool::annotateNewPoint()
{
    double pickedPoint[3];
    m_2DViewer->getEventWorldCoordinate(pickedPoint);
    m_2DViewer->putCoordinateInCurrentImageBounds(pickedPoint);

    bool firstPoint = false;
    if (!m_mainPolyline)
    {
        firstPoint = true;
        m_mainPolyline = new DrawerPolyline;
        
        m_mainPolyline->increaseReferenceCount();
    }
    
    m_mainPolyline->addPoint(pickedPoint);

    
    if (firstPoint)
    {
        m_2DViewer->getDrawer()->draw(m_mainPolyline);
    }
    
    else
    {
        m_mainPolyline->update();
    }

    if (!m_roiPolygon)
    {
        m_roiPolygon = new DrawerPolygon;
        
        m_roiPolygon->increaseReferenceCount();
    }
    
    m_roiPolygon->addVertix(pickedPoint);
}

void PolylineROITool::simulateClosingPolyline()
{
    if (m_mainPolyline && (m_mainPolyline->getNumberOfPoints() >= 1))
    {
        double pickedPoint[3];
        m_2DViewer->getEventWorldCoordinate(pickedPoint);
        m_2DViewer->putCoordinateInCurrentImageBounds(pickedPoint);

        if (!m_closingPolyline)
        {
            m_closingPolyline = new DrawerPolyline;
            
            m_closingPolyline->increaseReferenceCount();
            m_closingPolyline->setLinePattern(DrawerPrimitive::DiscontinuousLinePattern);
            m_2DViewer->getDrawer()->draw(m_closingPolyline);

            
            m_closingPolyline->addPoint(m_mainPolyline->getPoint(0));
            m_closingPolyline->addPoint(pickedPoint);
        }
        else
        {
            
            m_closingPolyline->setPoint(1, pickedPoint);
            if (m_mainPolyline->getNumberOfPoints() >= 2)
            {
                m_closingPolyline->setPoint(2, m_mainPolyline->getPoint(m_mainPolyline->getNumberOfPoints() - 1));
            }
            
            m_closingPolyline->update();
        }
        m_2DViewer->render();
    }
}

void PolylineROITool::closeForm()
{
    
    m_closingPolyline->decreaseReferenceCount();
    m_mainPolyline->decreaseReferenceCount();
    m_roiPolygon->decreaseReferenceCount();
    
    delete m_closingPolyline;
    delete m_mainPolyline;

    equalizeDepth();

    
    m_2DViewer->getDrawer()->draw(m_roiPolygon, m_2DViewer->getView(), m_2DViewer->getCurrentSlice());

    
    printData();

    
    
    m_roiPolygon = NULL;
}

void PolylineROITool::setTextPosition(DrawerText *text)
{
    double lastPoint[3];
    m_2DViewer->getEventWorldCoordinate(lastPoint);
    m_2DViewer->putCoordinateInCurrentImageBounds(lastPoint);

    QList<QVector<double> > pointsList = getBoundingBoxPoints();

    double closestPoint[3];
    int closestEdge;
    MathTools::getPointToClosestEdgeDistance(lastPoint, pointsList, true, closestPoint, closestEdge);

    const double Padding = 5.0;
    double paddingX = 0.0;
    double paddingY = 0.0;

    
    
    
    
    
    switch (closestEdge)
    {
        case 0:
            if (m_2DViewer->getView() == OrthogonalPlane::XYPlane)
            {
                paddingY = Padding;
                text->setVerticalJustification("Bottom");
            }
            else
            {
                paddingY = -Padding;
                text->setVerticalJustification("Top");
            }
            text->setHorizontalJustification("Centered");
            break;
        case 1:
            paddingX = Padding;
            text->setVerticalJustification("Centered");
            text->setHorizontalJustification("Left");
            break;
        case 2:
            if (m_2DViewer->getView() == OrthogonalPlane::XYPlane)
            {
                paddingY = -Padding;
                text->setVerticalJustification("Top");
            }
            else
            {
                paddingY = Padding;
                text->setVerticalJustification("Bottom");
            }
            text->setHorizontalJustification("Centered");
            break;
        case 3:
            paddingX = -Padding;
            text->setVerticalJustification("Centered");
            text->setHorizontalJustification("Right");
            break;
    }

    double closestPointInDisplay[3];
    
    m_2DViewer->computeWorldToDisplay(closestPoint[0], closestPoint[1], closestPoint[2], closestPointInDisplay);
    
    m_2DViewer->computeDisplayToWorld(closestPointInDisplay[0] + paddingX, closestPointInDisplay[1] + paddingY, closestPointInDisplay[2], closestPoint);

    text->setAttachmentPoint(closestPoint);
}

QList<QVector<double> > PolylineROITool::getBoundingBoxPoints()
{
    double bounds[6];
    m_roiPolygon->getBounds(bounds);

    int xIndex, yIndex, zIndex;
    m_2DViewer->getView().getXYZIndexes(xIndex, yIndex, zIndex);

    QList<QVector<double> > pointsList;
    QVector<double> point(3);
    point[xIndex] = bounds[xIndex * 2];
    point[yIndex] = bounds[yIndex * 2];
    point[zIndex] = bounds[zIndex * 2];
    pointsList << point;
    point[xIndex] = bounds[xIndex * 2 + 1];
    point[yIndex] = bounds[yIndex * 2];
    point[zIndex] = bounds[zIndex * 2];
    pointsList << point;
    point[xIndex] = bounds[xIndex * 2 + 1];
    point[yIndex] = bounds[yIndex * 2 + 1];
    point[zIndex] = bounds[zIndex * 2];
    pointsList << point;
    point[xIndex] = bounds[xIndex * 2];
    point[yIndex] = bounds[yIndex * 2 + 1];
    point[zIndex] = bounds[zIndex * 2];
    pointsList << point;

    return pointsList;
}

void PolylineROITool::initialize()
{
    
    if (!m_mainPolyline.isNull())
    {
        m_mainPolyline->decreaseReferenceCount();
        delete m_mainPolyline;
    }

    if (!m_closingPolyline.isNull())
    {
        m_closingPolyline->decreaseReferenceCount();
        delete m_closingPolyline;
    }

    if (!m_roiPolygon.isNull())
    {
        delete m_roiPolygon;
    }

    m_closingPolyline = NULL;
    m_mainPolyline = NULL;
    m_roiPolygon = NULL;
}

void PolylineROITool::equalizeDepth()
{
    int zIndex = m_2DViewer->getView().getZIndex();
    double z = m_2DViewer->getCurrentDisplayedImageDepth();
    int n = m_roiPolygon->getNumberOfPoints();
    for (int i = 0; i < n; i++)
    {
        const double *constPoint = m_roiPolygon->getVertix(i);
        double point[3] = { constPoint[0], constPoint[1], constPoint[2] };
        point[zIndex] = z;
        m_roiPolygon->setVertix(i, point);
    }
    m_roiPolygon->update();
}

}
