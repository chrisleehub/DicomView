#include "windowleveltool.h"
#include "q2dviewer.h"
#include "logging.h"
#include "voilutpresetstooldata.h"
#include "volumehelper.h"

#include <vtkCommand.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderWindow.h>

static constexpr double MinimumWindowWidth = 0.0001;

namespace dview {

WindowLevelTool::WindowLevelTool(QViewer *viewer, QObject *parent)
: Tool(viewer, parent)
{
    m_toolName = "WindowLevelTool";
    
    Q_ASSERT(m_viewer);

    m_2DViewer = dynamic_cast<Q2DViewer*>(m_viewer);

    reset();

    connect(m_viewer, SIGNAL(volumeChanged(Volume*)), SLOT(reset()));
}

WindowLevelTool::~WindowLevelTool()
{
    m_viewer->unsetCursor();
}

void WindowLevelTool::handleEvent(unsigned long eventID)
{
    switch (eventID)
    {
        case vtkCommand::RightButtonPressEvent:
            this->startWindowLevel();
            break;

        case vtkCommand::MouseMoveEvent:
            if (m_state != None)
            {
                this->doWindowLevel();
            }
            break;

        case vtkCommand::RightButtonReleaseEvent:
            this->endWindowLevel();
            break;

        default:
            break;
    }
}

void WindowLevelTool::reset()
{
    m_state = None;
}

void WindowLevelTool::startWindowLevel()
{
    VoiLut voiLut;

    if (m_2DViewer && m_2DViewer->getNumberOfInputs() > 1 && m_viewer->getInteractor()->GetShiftKey())
    {
        m_state = Burning;
        voiLut = m_2DViewer->getCurrentVoiLutInVolume(1);
    }
    else
    {
        m_state = WindowLevelling;
        voiLut = m_viewer->getCurrentVoiLut();
    }

    updateWindowLevellingBehaviour();

    m_initialWindow = voiLut.getWindowLevel().getWidth();
    m_initialLevel = voiLut.getWindowLevel().getCenter();
    m_initialLut = voiLut.getLut();
    m_initialLut.setName(voiLut.getOriginalLutExplanation());
    m_windowLevelStartPosition = m_viewer->getEventPosition();
    m_viewer->getInteractor()->GetRenderWindow()->SetDesiredUpdateRate(m_viewer->getInteractor()->GetDesiredUpdateRate());
}

void WindowLevelTool::doWindowLevel()
{
    m_viewer->setCursor(QCursor(QPixmap(":/images/cursors/contrast.svg")));
    m_windowLevelCurrentPosition = m_viewer->getEventPosition();

    QSize size = m_viewer->getRenderWindowSize();

    
    double dx = 4.0 * (m_windowLevelCurrentPosition.x() - m_windowLevelStartPosition.x()) / size.width();
    double dy = 4.0 * (m_windowLevelStartPosition.y() - m_windowLevelCurrentPosition.y()) / size.height();

    
    double initialWindowWidth = std::max(std::abs(m_initialWindow), MinimumWindowWidth);

    
    dx *= initialWindowWidth;
    dy *= initialWindowWidth;

    
    double newWindow;
    double newLevel;
    computeWindowLevelValues(dx, dy, newWindow, newLevel);

    VoiLut voiLut;

    if (m_viewer->getCurrentVoiLut().isWindowLevel())
    {
        voiLut = WindowLevel(newWindow, newLevel);
    }
    else
    {
        double oldX1 = m_initialLut.keys().first();
        double oldX2 = m_initialLut.keys().last();
        double newX1 = newLevel - newWindow / 2.0;
        double newX2 = newLevel + newWindow / 2.0;
        voiLut = VoiLut(m_initialLut.toNewRange(oldX1, oldX2, newX1, newX2), m_initialLut.name());
    }

    
    
    voiLut.setExplanation(VoiLutPresetsToolData::getCustomPresetName());

    if (m_state == WindowLevelling)
    {
        m_viewer->setVoiLut(voiLut);
    }
    else if (m_state == Burning)
    {
        m_2DViewer->setVoiLutInVolume(1, voiLut);
    }
}

void WindowLevelTool::endWindowLevel()
{
    m_viewer->unsetCursor();
    m_state = None;
    m_viewer->getInteractor()->GetRenderWindow()->SetDesiredUpdateRate(m_viewer->getInteractor()->GetStillUpdateRate());
    
    m_viewer->render();
}

void WindowLevelTool::updateWindowLevellingBehaviour()
{
    m_windowLevellingBehaviour = Default;
    
    if (!m_viewer)
    {
        return;
    }

    if (!m_viewer->hasInput())
    {
        return;
    }

    if (VolumeHelper::isPrimaryPET(m_viewer->getMainInput()) || VolumeHelper::isPrimaryNM(m_viewer->getMainInput()) || m_state == Burning)
    {
        m_windowLevellingBehaviour = FixedMinimum;
    }
}

void WindowLevelTool::computeWindowLevelValues(double deltaX, double deltaY, double &window, double &level)
{
    switch (m_windowLevellingBehaviour)
    {
        case FixedMinimum:
            computeWindowLevelValuesWithFixedMinimumBehaviour(deltaX, window, level);
            break;

        case Default:
        default:
            computeWindowLevelValuesWithDefaultBehaviour(deltaX, deltaY, window, level);
            break;
    }
}

void WindowLevelTool::computeWindowLevelValuesWithFixedMinimumBehaviour(double deltaX, double &window, double &level)
{
    
    
    
    window = deltaX + std::abs(m_initialWindow);
    window = std::max(window, MinimumWindowWidth);
    level = window * 0.5;   
    window = std::copysign(window, m_initialWindow);
}

void WindowLevelTool::computeWindowLevelValuesWithDefaultBehaviour(double deltaX, double deltaY, double &window, double &level)
{
    window = deltaX + m_initialWindow;

    
    if (window > -MinimumWindowWidth && window < MinimumWindowWidth)
    {
        window = std::copysign(MinimumWindowWidth, window);
    }

    level = m_initialLevel - deltaY;
}

}
