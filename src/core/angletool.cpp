#include "angletool.h"
#include "q2dviewer.h"
#include "drawer.h"
#include "drawerpolyline.h"
#include "drawertext.h"
#include "mathtools.h"

#include <algorithm>

#include <vtkRenderWindowInteractor.h>
#include <vtkCommand.h>

#include <QVector2D>
#include <QVector3D>

namespace dview {

AngleTool::AngleTool(QViewer *viewer, QObject *parent)
 : Tool(viewer, parent), m_mainPolyline(NULL), m_circlePolyline(NULL), m_state(None)
{
    m_toolName = "AngleTool";
    m_hasSharedData = false;

    m_2DViewer = Q2DViewer::castFromQViewer(viewer);
    
    connect(m_2DViewer, SIGNAL(volumeChanged(Volume*)), SLOT(initialize()));
}

AngleTool::~AngleTool()
{
    deleteTemporalRepresentation();
}

void AngleTool::deleteTemporalRepresentation()
{
    if (m_state != None)
    {
        
        
        if (m_mainPolyline)
        {
            m_mainPolyline->decreaseReferenceCount();
            delete m_mainPolyline;
        }

        if (m_circlePolyline)
        {
            m_circlePolyline->decreaseReferenceCount();
            delete m_circlePolyline;
        }

        m_state = None;
    }
}

void AngleTool::handleEvent(long unsigned eventID)
{
    switch (eventID)
    {
        case vtkCommand::LeftButtonPressEvent:
            handlePointAddition();
            break;

        case vtkCommand::MouseMoveEvent:
            simulateCorrespondingSegmentOfAngle();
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

void AngleTool::annotateFirstPoint()
{
    m_mainPolyline = new DrawerPolyline;

    
    double clickedWorldPoint[3];
    m_2DViewer->getEventWorldCoordinate(clickedWorldPoint);
    
    m_mainPolyline->addPoint(clickedWorldPoint);
    
    m_mainPolyline->increaseReferenceCount();
    m_2DViewer->getDrawer()->draw(m_mainPolyline);

    
    m_state = FirstPointFixed;
}

void AngleTool::fixFirstSegment()
{
    
    m_state = CenterFixed;

    
    m_circlePolyline = new DrawerPolyline;
    
    m_circlePolyline->increaseReferenceCount();
    m_2DViewer->getDrawer()->draw(m_circlePolyline);
}

void AngleTool::drawCircle()
{
    double *firstPoint = m_mainPolyline->getPoint(0);
    double *circleCentre = m_mainPolyline->getPoint(1);
    double *lastPoint = m_mainPolyline->getPoint(2);

    int xIndex, yIndex, zIndex;
    m_2DViewer->getView().getXYZIndexes(xIndex, yIndex, zIndex);
    QVector3D firstPointProjected(firstPoint[xIndex], firstPoint[yIndex], 0.0);
    QVector3D circleCentreProjected(circleCentre[xIndex], circleCentre[yIndex], 0.0);
    QVector3D lastPointProjected(lastPoint[xIndex], lastPoint[yIndex], 0.0);

    
    QVector3D firstSegment = MathTools::directorVector(circleCentreProjected, firstPointProjected);
    QVector3D secondSegment = MathTools::directorVector(circleCentreProjected, lastPointProjected);
    m_currentAngle = MathTools::angleInDegrees(firstSegment, secondSegment);

    
    double distance1 = firstSegment.length();
    double distance2 = secondSegment.length();
    double radius = qMin(distance1, distance2) / 4.0;

    
    double initialAngle = MathTools::angleInRadians(firstSegment.toVector2D());
    if (initialAngle < 0.0)
    {
        initialAngle += 2.0 * MathTools::PiNumber;
    }
    double finalAngle = MathTools::angleInRadians(secondSegment.toVector2D());
    if (finalAngle < 0.0)
    {
        finalAngle += 2.0 * MathTools::PiNumber;
    }
    
    
    if (finalAngle < initialAngle)
    {
        std::swap(initialAngle, finalAngle);
    }
    double angle = finalAngle - initialAngle;
    
    if (angle > MathTools::PiNumber)
    {
        angle = 2.0 * MathTools::PiNumber - angle;
        std::swap(initialAngle, finalAngle);
    }
    int degrees = qRound(angle * MathTools::RadiansToDegreesAsDouble);
    double increment = angle / degrees;

    
    m_circlePolyline->deleteAllPoints();
    for (int i = 0; i <= degrees; i++)
    {
        angle = initialAngle + i * increment;
        double newPoint[3];
        newPoint[xIndex] = cos(angle) * radius + circleCentre[xIndex];
        newPoint[yIndex] = sin(angle) * radius + circleCentre[yIndex];
        newPoint[zIndex] = 0.0;
        m_circlePolyline->addPoint(newPoint);
    }

    m_circlePolyline->update();
}

void AngleTool::handlePointAddition()
{
    if (m_2DViewer->hasInput())
    {
        if (m_2DViewer->getInteractor()->GetRepeatCount() == 0)
        {
            if (m_state == None)
            {
                this->annotateFirstPoint();
            }
            else if (m_state == FirstPointFixed)
            {
                this->fixFirstSegment();
            }
            else
            {
                
                m_state = None;
                finishDrawing();
            }
        }
    }
}

void AngleTool::simulateCorrespondingSegmentOfAngle()
{
    if (!m_mainPolyline)
    {
        return;
    }

    if (m_state != None)
    {
        
        double clickedWorldPoint[3];
        m_2DViewer->getEventWorldCoordinate(clickedWorldPoint);

        int pointIndex;
        if (m_state == FirstPointFixed)
        {
            pointIndex = 1;
        }
        else if (m_state == CenterFixed)
        {
            pointIndex = 2;
        }

        
        m_mainPolyline->setPoint(pointIndex, clickedWorldPoint);
        m_mainPolyline->update();

        if (m_state == CenterFixed)
        {
            drawCircle();
        }

        m_2DViewer->render();
    }
}

void AngleTool::finishDrawing()
{
    
    m_mainPolyline->decreaseReferenceCount();
    m_circlePolyline->decreaseReferenceCount();
    
    delete m_circlePolyline;

    
    m_2DViewer->getDrawer()->erasePrimitive(m_mainPolyline);
    equalizeDepth();
    m_2DViewer->getDrawer()->draw(m_mainPolyline, m_2DViewer->getView(), m_2DViewer->getCurrentSlice());

    
    DrawerText *text = new DrawerText;
    text->setText(tr("%1 degrees").arg(m_currentAngle, 0, 'f', 1));
    placeText(text);
    m_2DViewer->getDrawer()->draw(text, m_2DViewer->getView(), m_2DViewer->getCurrentSlice());
}

void AngleTool::placeText(DrawerText *angleText)
{
    
    const double Padding = 5.0;

    double *point1 = m_mainPolyline->getPoint(0);
    double *point2 = m_mainPolyline->getPoint(1);
    double *point3 = m_mainPolyline->getPoint(2);
    double position[3];
    const OrthogonalPlane &view = m_2DViewer->getView();
    int xIndex = view.getXIndex();
    int yIndex = view.getYIndex();

    
    if (point1[0] <= point2[0])
    {
        angleText->setHorizontalJustification("Left");
    }
    else
    {
        angleText->setHorizontalJustification("Right");
    }

    if (point3[xIndex] <= point2[xIndex])
    {
        angleText->setAttachmentPoint(point2);
    }
    else
    {
        double point2InDisplay[3];
        
        m_2DViewer->computeWorldToDisplay(point2[0], point2[1], point2[2], point2InDisplay);

        
        if (point2[yIndex] <= point3[yIndex])
        {
            point2InDisplay[1] -= Padding;
        }
        else
        {
            point2InDisplay[1] += Padding;
        }
        
        m_2DViewer->computeDisplayToWorld(point2InDisplay[0], point2InDisplay[1], point2InDisplay[2], position);

        
        angleText->setAttachmentPoint(position);
    }
}

void AngleTool::initialize()
{
    
    if (m_mainPolyline)
    {
        m_mainPolyline->decreaseReferenceCount();
        delete m_mainPolyline;
    }

    if (m_circlePolyline)
    {
        m_circlePolyline->decreaseReferenceCount();
        delete m_circlePolyline;
    }

    m_mainPolyline = NULL;
    m_circlePolyline = NULL;
    m_state = None;
}

void AngleTool::equalizeDepth()
{
    
    int zIndex = m_2DViewer->getView().getZIndex();
    double z = m_mainPolyline->getPoint(2)[zIndex];
    for (int i = 0; i < 2; i++)
    {
        double *point = m_mainPolyline->getPoint(i);
        point[zIndex] = z;
        m_mainPolyline->setPoint(i, point);
    }
    m_mainPolyline->update();
}

}
