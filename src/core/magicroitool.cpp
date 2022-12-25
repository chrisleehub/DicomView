#include "magicroitool.h"
#include "logging.h"
#include "q2dviewer.h"
#include "volume.h"
#include "drawer.h"
#include "drawerpolygon.h"
#include "drawertext.h"
#include "mathtools.h"
#include "sliceorientedvolumepixeldata.h"
#include "voxel.h"
#include "voxelindex.h"

#include <QApplication> 
#include <qmath.h>


#include <vtkCommand.h>
#include <vtkRenderWindowInteractor.h>

namespace dview {

const int MagicROITool::MagicSize = 3;
const double MagicROITool::InitialMagicFactor = 0.0;

MagicROITool::MagicROITool(QViewer *viewer, QObject *parent)
: ROITool(viewer, parent)
{
    m_magicFactor = InitialMagicFactor;
    m_minX = 0;
    m_maxX = 0;
    m_minY = 0;
    m_maxY = 0;
    m_lowerLevel = 0.0;
    m_upperLevel = 0.0;
    m_inputIndex = getROIInputIndex();
    m_toolName = "MagicROITool";

    m_roiPolygon = NULL;
    m_filledRoiPolygon = NULL;

    m_state = Ready;

    connect(m_2DViewer, SIGNAL(volumeChanged(Volume*)), SLOT(initialize()));
    connect(m_2DViewer, SIGNAL(sliceChanged(int)), SLOT(restartRegion()));
    connect(m_2DViewer, SIGNAL(phaseChanged(int)), SLOT(restartRegion()));
    connect(m_2DViewer, SIGNAL(viewChanged(int)), SLOT(restartRegion()));
    connect(m_2DViewer, SIGNAL(restored()), SLOT(restartRegion()));
}

MagicROITool::~MagicROITool()
{
    deleteTemporalRepresentation();
}

void MagicROITool::deleteTemporalRepresentation()
{
    if (!m_roiPolygon.isNull())
    {
        m_roiPolygon->decreaseReferenceCount();
        delete m_roiPolygon;
    }
    if (!m_filledRoiPolygon.isNull())
    {
        m_filledRoiPolygon->decreaseReferenceCount();
        delete m_filledRoiPolygon;
    }

    m_state = Ready;
}

void MagicROITool::initialize()
{
    
    if (!m_roiPolygon.isNull())
    {
        m_roiPolygon->decreaseReferenceCount();
        delete m_roiPolygon;
        m_2DViewer->render();
    }
    if (!m_filledRoiPolygon.isNull())
    {
        m_filledRoiPolygon->decreaseReferenceCount();
        delete m_filledRoiPolygon;
        m_2DViewer->render();
    }

    m_roiPolygon = NULL;
    m_filledRoiPolygon = NULL;

    m_inputIndex = getROIInputIndex();

    m_state = Ready;
}

void MagicROITool::handleEvent(unsigned long eventID)
{
    switch (eventID)
    {
        case vtkCommand::LeftButtonPressEvent:
            startRegion();
            break;
        case vtkCommand::LeftButtonReleaseEvent:
            endRegion();
            break;
        case vtkCommand::MouseMoveEvent:
            modifyRegionByFactor();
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

void MagicROITool::setTextPosition(DrawerText *text)
{
    double bounds[6];
    m_roiPolygon->getBounds(bounds);

    int xIndex, yIndex, zIndex;
    m_2DViewer->getView().getXYZIndexes(xIndex, yIndex, zIndex);

    double attachmentPoint[3];
    attachmentPoint[xIndex] = (bounds[xIndex * 2] + bounds[xIndex * 2 + 1]) / 2.0;
    attachmentPoint[zIndex] = bounds[zIndex * 2];
    if (m_2DViewer->getView() == OrthogonalPlane::XYPlane)
    {
        attachmentPoint[yIndex] = bounds[yIndex * 2 + 1];
    }
    else
    {
        attachmentPoint[yIndex] = bounds[yIndex * 2];
    }

    const double Padding = 5.0;
    double paddingY = 0.0;

    paddingY = -Padding;
    text->setVerticalJustification("Top");

    double attachmentPointInDisplay[3];
    
    m_2DViewer->computeWorldToDisplay(attachmentPoint[0], attachmentPoint[1], attachmentPoint[2], attachmentPointInDisplay);
    
    m_2DViewer->computeDisplayToWorld(attachmentPointInDisplay[0], attachmentPointInDisplay[1] + paddingY, attachmentPointInDisplay[2], attachmentPoint);

    text->setAttachmentPoint(attachmentPoint);
}

SliceOrientedVolumePixelData MagicROITool::getPixelData()
{
    return m_2DViewer->getCurrentPixelDataFromInput(m_inputIndex);
}

void MagicROITool::computeMaskBounds()
{
    auto extent = getPixelData().getExtent();   
    m_minX = extent[0];
    m_maxX = extent[1];
    m_minY = extent[2];
    m_maxY = extent[3];
}

double MagicROITool::getVoxelValue(const VoxelIndex &index) 
{
    return getPixelData().getVoxelValue(index).getComponent(0);
}

void MagicROITool::startRegion()
{
    if (m_state == Ready && m_2DViewer->hasInput())
    {
        if (m_2DViewer->getCurrentCursorImageCoordinateOnInput(m_pickedPosition, m_inputIndex))
        {
            
            
            VoxelIndex index = getPickedPositionVoxelIndex();   
            computeMaskBounds();

            if (index.x() == m_minX || index.x() == m_maxX || index.y() == m_minY || index.y() == m_maxY)
            {
                return;
            }

            m_pickedPositionInDisplayCoordinates = m_2DViewer->getEventPosition();
            m_magicFactor = InitialMagicFactor;
            m_roiPolygon = new DrawerPolygon;
            m_roiPolygon->increaseReferenceCount();
            m_2DViewer->getDrawer()->draw(m_roiPolygon);
            m_filledRoiPolygon = new DrawerPolygon();
            m_filledRoiPolygon->increaseReferenceCount();
            m_filledRoiPolygon->setFilled(true);
            m_filledRoiPolygon->setOpacity(0.5);
            m_2DViewer->getDrawer()->draw(m_filledRoiPolygon);
            m_state = Drawing;

            this->generateRegion();
        }
    }
}

void MagicROITool::endRegion()
{
    if (m_roiPolygon)
    {
        this->generateRegion();
        this->printData();
        
        m_roiPolygon->decreaseReferenceCount();
        
        m_2DViewer->getDrawer()->erasePrimitive(m_roiPolygon);
        m_2DViewer->getDrawer()->draw(m_roiPolygon, m_2DViewer->getView(), m_2DViewer->getCurrentSlice());
        
        m_roiPolygon = NULL;
    }

    if (m_filledRoiPolygon)
    {
        
        m_filledRoiPolygon->decreaseReferenceCount();
        
        m_2DViewer->getDrawer()->erasePrimitive(m_filledRoiPolygon);
        delete m_filledRoiPolygon;
        m_filledRoiPolygon = NULL;
    }

    m_state = Ready;
}

void MagicROITool::restartRegion()
{
    
    if (m_2DViewer->underMouse() && QApplication::mouseButtons().testFlag(Qt::LeftButton))
    {
        if (!m_filledRoiPolygon.isNull())
        {
            m_filledRoiPolygon->decreaseReferenceCount();
            delete m_filledRoiPolygon;
        }

        if (!m_roiPolygon.isNull())
        {
            m_roiPolygon->decreaseReferenceCount();
            delete m_roiPolygon;
        }

        m_state = Ready;
        startRegion();
    }
}

void MagicROITool::modifyRegionByFactor()
{
    if (m_state == Drawing)
    {
        const double ScaleFactor = 0.05;

        
        int displacement =  (m_viewer->getEventPosition() - m_pickedPositionInDisplayCoordinates).manhattanLength();
        m_magicFactor = displacement * ScaleFactor;
        if (m_magicFactor < 0.0)
        {
            m_magicFactor = 0.0;
        }

        this->generateRegion();
    }
}

void MagicROITool::generateRegion()
{
    computeMaskBounds();

    
    this->computeRegionMask();

    
    this->computePolygon();

    m_2DViewer->render();
}

int MagicROITool::getROIInputIndex() const
{
    if (!m_2DViewer)
    {
        return 0;
    }
    
    int index = 0;
    if (m_2DViewer->getNumberOfInputs() == 2)
    {
        QStringList modalities;
        modalities << m_2DViewer->getInput(0)->getModality() << m_2DViewer->getInput(1)->getModality();

        if (modalities.contains("CT") && modalities.contains("PT"))
        {
            if (m_2DViewer->getInput(1)->getModality() == "PT")
            {
                index = 1;
            }
        }
        else if (modalities.contains("CT") && modalities.contains("NM"))
        {
            if (m_2DViewer->getInput(1)->getModality() == "NM")
            {
                index = 1;
            }
        }
    }
    
    return index;
}

VoxelIndex MagicROITool::getPickedPositionVoxelIndex()
{
    return getPixelData().getVoxelIndex(m_pickedPosition);  
}

void MagicROITool::computeLevelRange()
{
    
    double standardDeviation = getStandardDeviation();
    
    
    double value = this->getVoxelValue(getPickedPositionVoxelIndex());
    m_lowerLevel = value - m_magicFactor * standardDeviation;
    m_upperLevel = value + m_magicFactor * standardDeviation;
}

void MagicROITool::computeRegionMask()
{
    this->computeLevelRange();

    
    if (m_minX == 0 && m_minY == 0)
    {
        m_mask = QVector<bool>((m_maxX + 1) * (m_maxY + 1), false);
    }
    else
    {
        DEBUG_LOG("ERROR: extension no comença a 0");
    }
    
    VoxelIndex index = getPickedPositionVoxelIndex();   
    double value = this->getVoxelValue(index);
    int x = index.x(), y = index.y(), z = index.z();

    if ((value >= m_lowerLevel) && (value <= m_upperLevel))
    {
        int maskIndex = getMaskVectorIndex(x, y);
        m_mask[maskIndex] = true;
    }
    else
    {
        DEBUG_LOG("Ha petat i sortim");
        return;
    }

    
    QVector<int> movements;
    
    int i = 0;
    bool found = false;
    int maskIndex = 0;
    while (i < 4 && !found)
    {
        this->doMovement(x, y, i);
        value = this->getVoxelValue(VoxelIndex(x, y, z));

        if ((value >= m_lowerLevel) && (value <= m_upperLevel))
        {
            maskIndex = getMaskVectorIndex(x, y);
            m_mask[maskIndex] = true;
            found = true;
            movements.push_back(i);
        }
        if (!found)
        {
            this->undoMovement(x, y, i);
        }
        ++i;
    }

    
    i = 0;
    while (movements.size() > 0)
    {
        found = false;
        while (i < 4 && !found)
        {
            this->doMovement(x, y, i);
            if ((x > m_minX) && (x < m_maxX) && (y > m_minY) && (y < m_maxY))
            {
                value = this->getVoxelValue(VoxelIndex(x, y, z));
                maskIndex = getMaskVectorIndex(x, y);
                if ((value >= m_lowerLevel) && (value <= m_upperLevel) && (!m_mask[maskIndex]))
                {
                    m_mask[maskIndex] = true;
                    found = true;
                    movements.push_back(i);
                    i = 0;
                }
            }
            if (!found)
            {
                this->undoMovement(x, y, i);
                ++i;
            }
        }
        if (!found)
        {
            this->undoMovement(x, y, movements.back());
            i = movements.back();
            ++i;
            movements.pop_back();
        }
    }
}

void MagicROITool::doMovement(int &x, int &y, int movement)
{
    switch (movement)
    {
        case MoveRight:
            x++;
            break;
        case MoveLeft:
            x--;
            break;
        case MoveUp:
            y++;
            break;
        case MoveDown:
            y--;
            break;
        default:
            DEBUG_LOG("Invalid movement");
    }
}

void MagicROITool::undoMovement(int &x, int &y, int movement)
{
    switch (movement)
    {
        case MoveRight:
            x--;
            break;
        case MoveLeft:
            x++;
            break;
        case MoveUp:
            y--;
            break;
        case MoveDown:
            y++;
            break;
        default:
            DEBUG_LOG("Invalid movement");
    }
}

void MagicROITool::computePolygon()
{
    int i = m_minX;
    int j;
    int maskIndex = 0;
    
    bool found = false;
    while ((i <= m_maxX) && !found)
    {
        j = m_minY;
        while ((j <= m_maxY) && !found)
        {
            maskIndex = getMaskVectorIndex(i, j);
            if (m_mask[maskIndex])
            {
                found = true;
            }
            ++j;
        }
        ++i;
    }

    
    int x = i - 1;
    int y = j - 1;
    m_roiPolygon->removeVertices();
    m_filledRoiPolygon->removeVertices();
    
    this->addPoint(7, x, y);
    this->addPoint(1, x, y);
    
    int nextX;
    int nextY;

    int direction = 0;

    bool loop = false;
    bool next = false;
    while (!loop)
    {
        this->getNextIndex(direction, x, y, nextX, nextY);
        next = getMaskValue(nextX, nextY);
        while (!next && !loop)
        {
            if (MathTools::isOdd(direction) && !next)
            {
                this->addPoint(direction, x, y);
                loop = this->isLoopReached();
            }
            direction = this->getNextDirection(direction);
            this->getNextIndex(direction, x, y, nextX, nextY);
            next = getMaskValue(nextX, nextY);
        }
        x = nextX;
        y = nextY;
        direction = this->getInverseDirection(direction);
        direction = this->getNextDirection(direction);
    }

    m_roiPolygon->update();
    m_filledRoiPolygon->update();
}

void MagicROITool::getNextIndex(int direction, int x, int y, int &nextX, int &nextY)
{
    switch (direction)
    {
        case LeftDown:
            nextX = x - 1;
            nextY = y - 1;
            break;
        case Down:
            nextX = x;
            nextY = y - 1;
            break;
        case RightDown:
            nextX = x + 1;
            nextY = y - 1;
            break;
        case Right:
            nextX = x + 1;
            nextY = y;
            break;
        case RightUp:
            nextX = x + 1;
            nextY = y + 1;
            break;
        case Up:
            nextX = x;
            nextY = y + 1;
            break;
        case LeftUp:
            nextX = x - 1;
            nextY = y + 1;
            break;
        case Left:
            nextX = x - 1;
            nextY = y;
            break;
        default:
            DEBUG_LOG("ERROR: This direction doesn't exist");
    }
}

int MagicROITool::getNextDirection(int direction)
{
    int nextDirection = direction + 1;
    return (nextDirection == 8)? 0: nextDirection;
}

int MagicROITool::getInverseDirection(int direction)
{
    return (direction + 4) % 8;
}

void MagicROITool::addPoint(int direction, int x, int y)
{
    int z = getPickedPositionVoxelIndex().z();
    Vector3 p1 = getPixelData().getWorldCoordinate(VoxelIndex(x, y, z));
    Vector3 p2;

    switch (direction)
    {
        case Down:
            p2 = getPixelData().getWorldCoordinate(VoxelIndex(x, y-1, z));
            break;
        case Right:
            p2 = getPixelData().getWorldCoordinate(VoxelIndex(x+1, y, z));
            break;
        case Up:
            p2 = getPixelData().getWorldCoordinate(VoxelIndex(x, y+1, z));
            break;
        case Left:
            p2 = getPixelData().getWorldCoordinate(VoxelIndex(x-1, y, z));
            break;
        default:
            DEBUG_LOG("ERROR: This direction doesn't exist");
    }

    Vector3 point = (p1 + p2) * 0.5;

    m_roiPolygon->addVertix(point.x, point.y, point.z);
    m_filledRoiPolygon->addVertix(point.x, point.y, point.z);
}

bool MagicROITool::isLoopReached()
{
    const double *firstVertix = this->m_roiPolygon->getVertix(0);
    const double *lastVertix = this->m_roiPolygon->getVertix(m_roiPolygon->getNumberOfPoints() - 1);
    return ((qAbs(firstVertix[0] - lastVertix[0]) < 0.0001)
         && (qAbs(firstVertix[1] - lastVertix[1]) < 0.0001)
         && (qAbs(firstVertix[2] - lastVertix[2]) < 0.0001));
}

double MagicROITool::getStandardDeviation()
{
    VoxelIndex index = getPickedPositionVoxelIndex();   
    int minX = qMax(index.x() - MagicSize, m_minX);
    int maxX = qMin(index.x() + MagicSize, m_maxX);
    int minY = qMax(index.y() - MagicSize, m_minY);
    int maxY = qMin(index.y() + MagicSize, m_maxY);
    int z = index.z();

    
    double mean = 0.0;
    double value;

    for (int i = minX; i <= maxX; ++i)
    {
        for (int j = minY; j <= maxY; ++j)
        {
            value = this->getVoxelValue(VoxelIndex(i, j, z));
            mean += value;
        }
    }

    int numberOfSamples = (maxX - minX + 1) * (maxY - minY + 1);
    mean = mean / (double)numberOfSamples;

    
    double deviation = 0.0;
    for (int i = minX; i <= maxX; ++i)
    {
        for (int j = minY; j <= maxY; ++j)
        {
            value = this->getVoxelValue(VoxelIndex(i, j, z));
            deviation += qPow(value - mean, 2);
        }
    }
    deviation = qSqrt(deviation / (double)numberOfSamples);
    return deviation;
}

int MagicROITool::getMaskVectorIndex(int x, int y) const
{
    return y * (m_maxX + 1) + x;
}

bool MagicROITool::getMaskValue(int x, int y) const
{
    if (MathTools::isInsideRange(x, m_minX, m_maxX) && MathTools::isInsideRange(y, m_minY, m_maxY))
    {
        int maskIndex = getMaskVectorIndex(x, y);
        return m_mask[maskIndex];
    }
    else
    {
        return false;
    }
}

}
