#include "seedtool.h"
#include "seedtooldata.h"
#include "q2dviewer.h"
#include "drawerpoint.h"
#include "drawer.h"

#include <vtkCommand.h>

#include <QVector>

namespace dview {

SeedTool::SeedTool(QViewer *viewer, QObject *parent)
 : Tool(viewer, parent)
{
    m_toolName = "SeedTool";
    m_hasSharedData = false;
    m_hasPersistentData = true;

    m_myData = new SeedToolData;

    m_2DViewer = Q2DViewer::castFromQViewer(viewer);

    m_state = None;
    m_drawn = false;
    m_myData->setVolume(m_2DViewer->getMainInput());
}

SeedTool::~SeedTool()
{
}

void SeedTool::handleEvent(unsigned long eventID)
{
    switch (eventID)
    {
        case vtkCommand::LeftButtonPressEvent:
            setSeed();
            break;

        case vtkCommand::MouseMoveEvent:
            doSeeding();
            break;

        case vtkCommand::LeftButtonReleaseEvent:
            endSeeding();
            break;

        default:
            break;
    }
}

void SeedTool::setToolData(ToolData *data)
{
    
    if (m_myData != data)
    {
        
        m_toolData = data;
        m_myData = qobject_cast<SeedToolData*>(data);
        
        if (m_2DViewer->getMainInput() != m_myData->getVolume())
        {
            
            m_drawn = false;
            m_myData->setVolume(m_2DViewer->getMainInput());
            
            m_myData->setPoint(NULL);
        }
        else
        {
            
            m_drawn = true;
            m_2DViewer->getDrawer()->erasePrimitive(m_myData->getPoint());
            m_myData->setPoint(NULL);
            m_myData->setSeedPosition(m_myData->getSeedPosition());
            m_2DViewer->getDrawer()->draw(m_myData->getPoint(), m_2DViewer->getView(), m_2DViewer->getCurrentSlice());
        }
    }
}

void SeedTool::setSeed()
{
    Q_ASSERT(m_2DViewer);

    m_state = Seeding;
    updateSeedPosition();
}

void SeedTool::doSeeding()
{
    Q_ASSERT(m_2DViewer);

    if (m_state == Seeding)
    {
        updateSeedPosition();
    }
}

void SeedTool::endSeeding()
{
    m_state = None;
}

void SeedTool::updateSeedPosition()
{
    Q_ASSERT(m_2DViewer);

    double xyz[3];
    if (m_2DViewer->getCurrentCursorImageCoordinate(xyz))
    {
        QVector<double> seedPosition(3);
        seedPosition[0] = xyz[0];
        seedPosition[1] = xyz[1];
        seedPosition[2] = xyz[2];

        

        m_myData->setSeedPosition(seedPosition);
        
        
        m_2DViewer->setSeedPosition(xyz);
        emit seedChanged(seedPosition[0], seedPosition[1], seedPosition[2]);

        if (!m_drawn)
        {
            m_2DViewer->getDrawer()->draw(m_myData->getPoint(), m_2DViewer->getView(), m_2DViewer->getCurrentSlice());
            m_drawn = true;
        }
        else
        {
            m_myData->getPoint()->update();
            m_2DViewer->render();
        }

        
    }
}

void SeedTool::setSeed(QVector<double> seedPosition, int slice)
{
    Q_ASSERT(m_2DViewer);

    m_myData->setSeedPosition(seedPosition);
    double xyz[3];
    xyz[0] = seedPosition[0];
    xyz[1] = seedPosition[1];
    xyz[2] = seedPosition[2];
    m_2DViewer->setSeedPosition(xyz);
    emit seedChanged(seedPosition[0], seedPosition[1], seedPosition[2]);
    
    m_2DViewer->getDrawer()->draw(m_myData->getPoint(), m_2DViewer->getView(), slice);
}

ToolData *SeedTool::getToolData() const
{
    return m_myData;
}

}
