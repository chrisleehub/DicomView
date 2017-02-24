#include "cursor3dtool.h"

#include "cursor3dtool.h"
#include "cursor3dtooldata.h"
#include "q2dviewer.h"
#include "logging.h"
#include "volume.h"
#include "series.h"
#include "image.h"
#include "imageplane.h"
#include "drawercrosshair.h"
#include "drawer.h"
#include "slicelocator.h"

#include <vtkCommand.h>

namespace dview {

Cursor3DTool::Cursor3DTool(QViewer *viewer, QObject *parent)
 : Tool(viewer, parent)
{
    m_toolName = "Cursor3DTool";
    m_hasSharedData = true;

    m_myData = new Cursor3DToolData;
    m_toolData = m_myData;
    connect(m_toolData, SIGNAL(changed()), SLOT(updateProjectedPoint()));
    connect(m_toolData, SIGNAL(turnOffCursor()), SLOT(hideCursor()));

    m_2DViewer = Q2DViewer::castFromQViewer(viewer);

    m_state = None;

    m_sliceLocator = new SliceLocator;
    
    
    connect(m_2DViewer, SIGNAL(volumeChanged(Volume*)), SLOT(refreshReferenceViewerData()));
    connect(m_2DViewer, SIGNAL(selected()), SLOT(refreshReferenceViewerData()));
    connect(m_2DViewer, SIGNAL(volumeChanged(Volume*)), SLOT(handleImageChange()));
    connect(m_2DViewer, SIGNAL(anatomicalViewChanged(AnatomicalPlane)), SLOT(handleImageChange()));
    connect(m_2DViewer, SIGNAL(sliceChanged(int)), SLOT(handleImageChange()));
    connect(m_2DViewer, &Q2DViewer::restored, this, &Cursor3DTool::handleImageChange);

    refreshReferenceViewerData();

    m_crossHair = NULL;
}

Cursor3DTool::~Cursor3DTool()
{
    if (m_crossHair)
    {
        
        m_crossHair->decreaseReferenceCount();
        delete m_crossHair;
    }
    m_viewer->unsetCursor();
    delete m_sliceLocator;
}

void Cursor3DTool::setToolData(ToolData *data)
{
    m_toolData = data;
    m_myData = qobject_cast<Cursor3DToolData*>(data);
    connect(m_toolData, SIGNAL(changed()), SLOT(updateProjectedPoint()));
    connect(m_toolData, SIGNAL(turnOffCursor()), SLOT(hideCursor()));

    if (m_2DViewer->isActive())
    {
        refreshReferenceViewerData();
    }
}

void Cursor3DTool::handleEvent(long unsigned eventID)
{
    switch (eventID)
    {
        case vtkCommand::LeftButtonPressEvent:
            initializePosition();
            break;

        case vtkCommand::MouseMoveEvent:
            updatePosition();
            break;

        case vtkCommand::LeftButtonReleaseEvent:
            removePosition();
            break;
    }
}

void Cursor3DTool::initializePosition()
{
    if (!m_2DViewer->hasInput())
    {
        return;
    }

    m_viewer->setCursor(QCursor(Qt::BlankCursor));
    m_state = Computing;

    if (!m_crossHair)
    {
        createNewCrossHair();
    }

    updatePosition();
}

void Cursor3DTool::updatePosition()
{
    
    
    if (m_2DViewer->isActive() && m_state == Computing)
    {
        double xyz[3];

        
        
        if (m_2DViewer->getCurrentCursorImageCoordinate(xyz))
        {
            double dicomWorldPosition[4];
            if (m_2DViewer->getDicomWorldCoordinates(xyz, dicomWorldPosition))
            {
                
                m_crossHair->setCentrePoint(xyz[0], xyz[1], xyz[2]);
                m_crossHair->setVisibility(true);
                m_crossHair->update();
                m_2DViewer->render();
                
                m_myData->setOriginPointPosition(dicomWorldPosition);
            }
        }

    }
}

void Cursor3DTool::removePosition()
{
    if (m_state == Computing)
    {
        m_state = None;
        m_viewer->unsetCursor();
    }
}

void Cursor3DTool::updateProjectedPoint()
{
    
    if (!m_2DViewer->isActive() && m_2DViewer->hasInput())
    {
        if (!m_crossHair && m_2DViewer->hasInput())
        {
            createNewCrossHair();
        }

        
        if (m_myFrameOfReferenceUID == m_myData->getFrameOfReferenceUID())
        {
            projectPoint();
        }
        else
        {
            m_crossHair->setVisibility(false);
        }

        m_crossHair->update();
        m_2DViewer->render();
    }
}

void Cursor3DTool::projectPoint()
{
    m_sliceLocator->setVolume(m_2DViewer->getMainInput());
    m_sliceLocator->setPlane(m_2DViewer->getView());
    int nearestSlice = m_sliceLocator->getNearestSlice(m_myData->getOriginPointPosition());

    if (nearestSlice != -1)
    {
        m_2DViewer->setSlice(nearestSlice);
        double position[3];
        m_2DViewer->projectDICOMPointToCurrentDisplayedImage(m_myData->getOriginPointPosition(), position);
        m_crossHair->setCentrePoint(position[0], position[1], position[2]);
        m_crossHair->setVisibility(true);
    }
    else
    {
        
        m_crossHair->setVisibility(false);
    }
}

void Cursor3DTool::updateFrameOfReference()
{
    
    Q_ASSERT(m_2DViewer->hasInput());

    
    
    Image *image = m_2DViewer->getMainInput()->getImage(0);
    if (image)
    {
        Series *series = image->getParentSeries();
        
        m_myFrameOfReferenceUID = series->getFrameOfReferenceUID();
        m_myInstanceUID = series->getInstanceUID();
        
        m_myData->setFrameOfReferenceUID(m_myFrameOfReferenceUID);
        m_myData->setInstanceUID(m_myInstanceUID);
    }
    else
    {
        DEBUG_LOG("EL nou volum no té series NUL!");
    }
}

void Cursor3DTool::refreshReferenceViewerData()
{
    
    if (m_2DViewer->hasInput())
    {
        updateFrameOfReference();
    }
}

void Cursor3DTool::handleImageChange()
{
    if (m_2DViewer->isActive() && m_state == None)
    {
        m_myData->hideCursors();
    }
    else
    {
        updatePosition();
    }
}

void Cursor3DTool::hideCursor()
{
    if (!m_crossHair)
    {
        return;
    }

    if (m_crossHair->isVisible())
    {
        m_crossHair->setVisibility(false);
        m_crossHair->update();
        m_2DViewer->render();
    }
}

void Cursor3DTool::createNewCrossHair()
{
    m_crossHair = new DrawerCrossHair;

    
    m_crossHair->increaseReferenceCount();

    m_crossHair->setVisibility(false);
    m_2DViewer->getDrawer()->draw(m_crossHair);
}

}
