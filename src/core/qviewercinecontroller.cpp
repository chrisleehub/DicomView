#include "qviewercinecontroller.h"



#include "q2dviewer.h"

#include "volume.h"
#include "logging.h"


#include <QAction>
#include <QBasicTimer>
#include <QDir>
#include <QTimerEvent>

namespace dview {

QViewerCINEController::QViewerCINEController(QObject *parent)
: QObject(parent), m_firstSliceInterval(0), m_lastSliceInterval(0), m_nextStep(1), m_velocity(1), m_2DViewer(0), m_playing(false),
  m_cineDimension(TemporalDimension), m_loopEnabled(false), m_boomerangEnabled(false)
{
    m_timer = new QBasicTimer();

    m_playAction = new QAction(this);

    m_playAction->setIcon(QIcon(":/images/icons/media-playback-start.svg"));
    m_playAction->setText(tr("Play"));
    connect(m_playAction, SIGNAL(triggered()), SLOT(play()));

    m_boomerangAction = new QAction(this);
    m_boomerangAction->setIcon(QIcon(":/images/icons/media-playlist-boomerang.svg"));
    m_boomerangAction->setCheckable(true);
    connect(m_boomerangAction, SIGNAL(triggered(bool)), SLOT(enableBoomerang(bool)));

    m_loopAction = new QAction(this);
    m_loopAction->setIcon(QIcon(":/images/icons/media-playlist-repeat.svg"));
    m_loopAction->setCheckable(true);
    connect(m_loopAction, SIGNAL(triggered(bool)), SLOT(enableLoop(bool)));
}

QViewerCINEController::~QViewerCINEController()
{
    delete m_timer;
}

void QViewerCINEController::setInputViewer(QViewer *viewer)
{
    if (m_2DViewer)
    {
        disconnect(m_2DViewer, 0, this, 0);
    }

    m_2DViewer = Q2DViewer::castFromQViewer(viewer);
    if (!m_2DViewer)
    {
        return;
    }

    connect(m_2DViewer, SIGNAL(volumeChanged(Volume*)), SLOT(resetCINEInformation(Volume*)));
    connect(m_2DViewer, &Q2DViewer::slabThicknessChanged, this, &QViewerCINEController::updateSliceRange);

    resetCINEInformation(m_2DViewer->getMainInput());
}

void QViewerCINEController::setCINEDimension(int dimension)
{
    
    if (dimension != SpatialDimension && dimension != TemporalDimension)
    {
        DEBUG_LOG("Paràmetre ilegal!");
    }
    else
    {
        m_cineDimension = dimension;
    }
}

QAction *QViewerCINEController::getPlayAction() const
{
    return m_playAction;
}

QAction *QViewerCINEController::getLoopAction() const
{
    return m_loopAction;
}

QAction *QViewerCINEController::getBoomerangAction() const
{
    return m_boomerangAction;
}

void QViewerCINEController::play()
{
    if (!m_playing)
    {
        m_playing = true;
        m_playAction->setIcon(QIcon(":/images/icons/media-playback-pause.svg"));
        m_playAction->setText(tr("Pause"));
        emit playing();
        m_timer->start(1000 / m_velocity, this);
    }
    else
    {
        pause();
    }
}

void QViewerCINEController::pause()
{
    m_timer->stop();
    m_playing = false;
    m_playAction->setIcon(QIcon(":/images/icons/media-playback-start.svg"));
    m_playAction->setText(tr("Play"));
    emit paused();
}

void QViewerCINEController::setVelocity(int imagesPerSecond)
{
    m_velocity = imagesPerSecond;
    emit velocityChanged(m_velocity);
    if (m_playing)
    {
        m_timer->start(1000 / m_velocity, this);
    }
}

void QViewerCINEController::enableLoop(bool enable)
{
    m_loopEnabled = enable;
    if (!m_loopEnabled)
    {
        pause();
    }
}

void QViewerCINEController::enableBoomerang(bool enable)
{
    m_boomerangEnabled = enable;
}

void QViewerCINEController::setPlayInterval(int firstImage, int lastImage)
{
    m_firstSliceInterval = firstImage;
    m_lastSliceInterval = lastImage;
}

void QViewerCINEController::timerEvent(QTimerEvent *event)
{
    if (event->timerId() == m_timer->timerId())
    {
        handleCINETimerEvent();
    }
}

void QViewerCINEController::handleCINETimerEvent()
{
    if (!m_2DViewer)
    {
        return;
    }

    int currentImageIndex;
    int nextImageIndex;

    if (m_cineDimension == TemporalDimension)
    {
        currentImageIndex = m_2DViewer->getCurrentPhase();
    }
    else
    {
        currentImageIndex = m_2DViewer->getCurrentSlice();
    }

    
    if (currentImageIndex == m_lastSliceInterval)
    {
        if (m_loopEnabled)
        {
            if (m_boomerangEnabled)
            {
                m_nextStep = -1;
                nextImageIndex = currentImageIndex + m_nextStep;
            }
            else
            {
                nextImageIndex = m_firstSliceInterval;
            }
        }
        else if (m_boomerangEnabled)
        {
            
            m_nextStep = 1;
        }
        else
        {
            
            nextImageIndex = m_firstSliceInterval;
            pause();
        }
    }
    
    else if ((currentImageIndex == m_firstSliceInterval))
    {
        
        if (m_loopEnabled                       )
        {
            m_nextStep = 1;
            nextImageIndex = currentImageIndex + m_nextStep;
        }
        else
        {
            
            if (m_nextStep == -1)
            {
                m_nextStep = 1;
                pause();
            }
            
            else
            {
                nextImageIndex = currentImageIndex + m_nextStep;
            }
        }
    }
    else
    {
        nextImageIndex = currentImageIndex + m_nextStep;
    }

    if (m_cineDimension == TemporalDimension)
    {
        m_2DViewer->setPhase(nextImageIndex);
    }
    else
    {
        m_2DViewer->setSlice(nextImageIndex);
    }
}

void QViewerCINEController::resetCINEInformation(Volume *input)
{
    if (input)
    {
        int phases = input->getNumberOfPhases();
        if (phases > 1)
        {
            
            setCINEDimension(TemporalDimension);
            setVelocity(input->getNumberOfPhases());
        }
        else
        {
            
            
            setCINEDimension(SpatialDimension);
            
            setVelocity(10);
        }

        this->updateSliceRange();
    }
}

void QViewerCINEController::updateSliceRange()
{
    if (!m_2DViewer->hasInput())
    {
        return;
    }

    if (m_cineDimension == SpatialDimension)
    {
        m_firstSliceInterval = m_2DViewer->getMinimumSlice();
        m_lastSliceInterval = m_2DViewer->getMaximumSlice();
    }
    else
    {
        m_firstSliceInterval = 0;
        m_lastSliceInterval = m_2DViewer->getNumberOfPhases() - 1;
    }
}

}
