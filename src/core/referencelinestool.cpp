#include "referencelinestool.h"
#include "referencelinestooldata.h"
#include "q2dviewer.h"
#include "logging.h"
#include "volume.h"
#include "series.h"
#include "image.h"
#include "imageplane.h"
#include "drawer.h"
#include "drawerpolygon.h"
#include "drawerline.h"
#include "mathtools.h"

#include <vtkPlane.h>

namespace dview {

const QString ReferenceLinesTool::ReferenceLinesDrawerGroup("ReferenceLines");

const double ReferenceLinesTool::MinimumAngleConstraint = 45.0;
const double ReferenceLinesTool::MaximumAngleConstraint = 135.0;

ReferenceLinesTool::ReferenceLinesTool(QViewer *viewer, QObject *parent)
 : Tool(viewer, parent), m_projectedReferencePlane(0), m_showPlaneThickness(true), m_planesToProject(SingleImage)
{
    m_toolName = "ReferenceLinesTool";
    m_hasSharedData = true;

    m_myData = new ReferenceLinesToolData;
    m_toolData = m_myData;
    connect(m_myData, SIGNAL(changed()), SLOT(updateProjectionLines()));

    m_2DViewer = Q2DViewer::castFromQViewer(viewer);








    initialize();

    
    connect(m_2DViewer, SIGNAL(volumeChanged(Volume*)), SLOT(updateDataForCurrentInput()));
    
    connect(m_2DViewer, SIGNAL(sliceChanged(int)), SLOT(updateReferenceImagePlanesToProject()));
    connect(m_2DViewer, &Q2DViewer::viewChanged, this, &ReferenceLinesTool::updateReferenceImagePlanesToProject);
    
    connect(m_2DViewer, &Q2DViewer::slabThicknessChanged, this, &ReferenceLinesTool::updateReferenceImagePlanesToProject);

    connect(m_2DViewer, SIGNAL(selected()), SLOT(setAsReferenceViewer()));
}

ReferenceLinesTool::~ReferenceLinesTool()
{





    
    foreach (DrawerLine *line, m_projectedIntersectionLines)
    {
        
        line->decreaseReferenceCount();
        delete line;
    }
    foreach (DrawerLine *backgroundLine, m_backgroundProjectedIntersectionLines)
    {
        
        backgroundLine->decreaseReferenceCount();
        delete backgroundLine;
    }

    if (m_2DViewer->isActive())
    {
        m_myData->setFrameOfReferenceUID(QString());
    }
}

void ReferenceLinesTool::initialize()
{
    updateFrameOfReference();
    if (m_2DViewer->isActive())
    {
        m_2DViewer->getDrawer()->disableGroup(ReferenceLinesDrawerGroup);
        updateReferenceImagePlanesToProject();
    }
    else
    {
        updateProjectionLines();
    }
}

void ReferenceLinesTool::setToolData(ToolData *data)
{
    
    disconnect(m_myData, SIGNAL(changed()), this, SLOT(updateProjectionLines()));
    delete m_myData;

    
    m_toolData = data;
    m_myData = qobject_cast<ReferenceLinesToolData*>(data);
    
    connect(m_myData, SIGNAL(changed()), SLOT(updateProjectionLines()));

    
    
    initialize();
}

void ReferenceLinesTool::updateProjectionLines()
{
    
    if (!m_2DViewer->isActive() && m_2DViewer->hasInput())
    {
        
        
        if (m_myFrameOfReferenceUID == m_myData->getFrameOfReferenceUID() && !m_myFrameOfReferenceUID.isEmpty())
        {
            QList<ImagePlane*> planesToProject = m_myData->getPlanesToProject();
            
            checkAvailableLines();
            if (planesToProject.count() == 0)
            {
                m_2DViewer->getDrawer()->disableGroup(ReferenceLinesDrawerGroup);
            }
            else
            {
                int drawerLineOffset = 0;
                foreach (ImagePlane *referencePlane, planesToProject)
                {
                    
                    ImagePlane *localizerPlane = m_2DViewer->getCurrentImagePlane();
                    projectIntersection(referencePlane, localizerPlane, drawerLineOffset);
                    delete localizerPlane;
                    drawerLineOffset += m_showPlaneThickness ? 2 : 1;
                }
            }
        }
        else
        {
            m_2DViewer->getDrawer()->disableGroup(ReferenceLinesDrawerGroup);
        }
    }
    else
    {
        
        m_2DViewer->getDrawer()->disableGroup(ReferenceLinesDrawerGroup);
    }
}

void ReferenceLinesTool::projectIntersection(ImagePlane *referencePlane, ImagePlane *localizerPlane, int drawerLineOffset)
{
    if (!(referencePlane && localizerPlane))
    {
        return;
    }

    
    if (!meetAngleConstraint(localizerPlane, referencePlane))
    {
        m_2DViewer->getDrawer()->disableGroup(ReferenceLinesDrawerGroup);
        return;
    }
    
    
    if (*localizerPlane != *referencePlane)
    {

        
        

        QList<ImagePlane::CornersLocation> cornerLocations;
        if (m_showPlaneThickness)
        {
            
            cornerLocations << ImagePlane::Upper << ImagePlane::Lower;
        }
        else
        {
            
            cornerLocations << ImagePlane::Central;
        }

        if (computeIntersectionAndUpdateProjectionLines(localizerPlane, referencePlane, cornerLocations, drawerLineOffset))
        {
            m_2DViewer->getDrawer()->enableGroup(ReferenceLinesDrawerGroup);
        }
        else
        {
            m_2DViewer->getDrawer()->disableGroup(ReferenceLinesDrawerGroup);
        }
    }
    else
    {
        m_2DViewer->getDrawer()->disableGroup(ReferenceLinesDrawerGroup);
    }
}

bool ReferenceLinesTool::computeIntersectionAndUpdateProjectionLines(ImagePlane *localizerPlane, ImagePlane *referencePlane,
                                                                     const QList<ImagePlane::CornersLocation> &cornerLocations, int lineOffset)
{
    bool hasEnoughIntersections = true;
    int numberOfIntersections = 0;
    for (int i = 0; i < cornerLocations.size(); ++i)
    {
        Vector3 firstIntersectionPoint, secondIntersectionPoint;
        numberOfIntersections = referencePlane->getIntersections(localizerPlane, firstIntersectionPoint, secondIntersectionPoint, cornerLocations.at(i));
        if (numberOfIntersections)
        {
            updateProjectionLinesFromIntersections(firstIntersectionPoint.toArray().data(), secondIntersectionPoint.toArray().data(), lineOffset + i);
            hasEnoughIntersections = hasEnoughIntersections && true;
        }
        else
        {
            resetProjectedLine(lineOffset + i);
            hasEnoughIntersections = hasEnoughIntersections && false;
        }
    }

    return hasEnoughIntersections;
}

void ReferenceLinesTool::updateProjectionLinesFromIntersections(double firstIntersectionPoint[3], double secondIntersectionPoint[3], int lineOffset)
{
    m_2DViewer->projectDICOMPointToCurrentDisplayedImage(firstIntersectionPoint, firstIntersectionPoint);
    m_2DViewer->projectDICOMPointToCurrentDisplayedImage(secondIntersectionPoint, secondIntersectionPoint);

    updateProjectedLine(lineOffset, firstIntersectionPoint, secondIntersectionPoint);
}

void ReferenceLinesTool::updateProjectedLine(int lineOffset, double firstPoint[3], double secondPoint[3])
{
    
    m_projectedIntersectionLines[lineOffset]->setFirstPoint(firstPoint);
    m_projectedIntersectionLines[lineOffset]->setSecondPoint(secondPoint);
    
    m_backgroundProjectedIntersectionLines[lineOffset]->setFirstPoint(firstPoint);
    m_backgroundProjectedIntersectionLines[lineOffset]->setSecondPoint(secondPoint);
}

void ReferenceLinesTool::resetProjectedLine(int lineOffset)
{
    double voidPoint[3] = { 0.0, 0.0, 0.0 };

    updateProjectedLine(lineOffset, voidPoint, voidPoint);
}

void ReferenceLinesTool::projectPlane(ImagePlane *planeToProject)
{
    auto planeCorners = planeToProject->getCentralCorners();
    double projectedVertix1[3], projectedVertix2[3], projectedVertix3[3], projectedVertix4[3];

    m_2DViewer->projectDICOMPointToCurrentDisplayedImage(planeCorners.topLeft.toArray().data(), projectedVertix1);
    m_2DViewer->projectDICOMPointToCurrentDisplayedImage(planeCorners.topRight.toArray().data(), projectedVertix2);
    m_2DViewer->projectDICOMPointToCurrentDisplayedImage(planeCorners.bottomRight.toArray().data(), projectedVertix3);
    m_2DViewer->projectDICOMPointToCurrentDisplayedImage(planeCorners.bottomLeft.toArray().data(), projectedVertix4);

    
    m_projectedReferencePlane->setVertix(0, projectedVertix1);
    m_projectedReferencePlane->setVertix(1, projectedVertix2);
    m_projectedReferencePlane->setVertix(2, projectedVertix3);
    m_projectedReferencePlane->setVertix(3, projectedVertix4);
    m_2DViewer->getDrawer()->enableGroup(ReferenceLinesDrawerGroup);
}

void ReferenceLinesTool::updateFrameOfReference()
{
    if (!m_2DViewer->hasInput())
    {
        
        m_myFrameOfReferenceUID.clear();
    }
    else
    {
        
        
        Image *image = m_2DViewer->getMainInput()->getImage(0);
        if (image)
        {
            
            m_myFrameOfReferenceUID = image->getParentSeries()->getFrameOfReferenceUID();
        }
        else
        {
            
            m_myFrameOfReferenceUID.clear();
            DEBUG_LOG("EL nou volum no té series NUL!");
        }
    }
    
    if (m_2DViewer->isActive())
    {
        m_myData->setFrameOfReferenceUID(m_myFrameOfReferenceUID);
    }
}

void ReferenceLinesTool::updateReferenceImagePlanesToProject()
{
    if (!m_2DViewer->isActive())
    {
        updateProjectionLines();
        return;
    }

    switch (m_planesToProject)
    {
        case SingleImage:
            {
                ImagePlane *plane = m_2DViewer->getCurrentImagePlane();
                if (m_2DViewer->isThickSlabActive())
                {
                    plane->setThickness(m_2DViewer->getSlabThickness());
                }
                m_myData->setPlanesToProject(plane);
            }
            break;

        case AllImages:
            
            break;
    }
}

void ReferenceLinesTool::updateDataForCurrentInput()
{
    
    updateFrameOfReference();
    
    
    
    
    

    
    
    if (!m_2DViewer->isActive())
    {
        updateProjectionLines();
    }
    else
    {
        setAsReferenceViewer();
    }
}

void ReferenceLinesTool::setAsReferenceViewer()
{
    if (!m_2DViewer->isActive())
    {
        return;
    }
    
    
    m_2DViewer->getDrawer()->disableGroup(ReferenceLinesDrawerGroup);
    updateFrameOfReference();
    updateReferenceImagePlanesToProject();
}

DrawerLine* ReferenceLinesTool::createNewLine(bool isBackgroundLine)
{
    DrawerLine *line = new DrawerLine;
    
    line->increaseReferenceCount();
    line->setVisibility(false);
    line->setLineWidth(1.5);

    if (isBackgroundLine)
    {
        line->setColor(QColor(0, 0, 0));
        line->setOpacity(0.85);
    }
    else
    {
        line->setColor(QColor(33, 202, 79));
    }

    return line;
}

void ReferenceLinesTool::checkAvailableLines()
{
    int planesToProject = m_myData->getPlanesToProject().count();
    int neededLines = planesToProject;
    if (m_showPlaneThickness)
    {
        neededLines *= 2;
    }

    createAndRemoveLines(neededLines, m_backgroundProjectedIntersectionLines, true);
    createAndRemoveLines(neededLines, m_projectedIntersectionLines, false);
}

void ReferenceLinesTool::createAndRemoveLines(int neededLines, QList<DrawerLine*> &linesList, bool areBackgroundLines)
{
    int numberOfLines = linesList.count();

    
    if (neededLines > numberOfLines)
    {
        int linesToCreate = neededLines - numberOfLines;
        
        for (int i = 0; i < linesToCreate; i++)
        {
            DrawerLine *line = createNewLine(areBackgroundLines);
            m_2DViewer->getDrawer()->draw(line);
            m_2DViewer->getDrawer()->addToGroup(line, ReferenceLinesDrawerGroup);
            linesList << line;
        }
    }
    else if (neededLines < numberOfLines)
    {
        int linesToRemove = numberOfLines - neededLines;
        
        for (int i = 0; i < linesToRemove; i++)
        {
            DrawerLine *line = linesList.takeLast();
            
            line->decreaseReferenceCount();
            delete line;
        }
    }
}

bool ReferenceLinesTool::meetAngleConstraint(ImagePlane *firstPlane, ImagePlane *secondPlane)
{
    if (!firstPlane || !secondPlane)
    {
        return false;
    }

    
    double angle = MathTools::angleInDegrees(firstPlane->getImageOrientation().getNormalVector(), secondPlane->getImageOrientation().getNormalVector());
    
    if (fabs(angle) < MinimumAngleConstraint || fabs(angle) > MaximumAngleConstraint)
    {
        return false;
    }
    else
    {
        return true;
    }

}

}
