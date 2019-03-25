#include "qnotificationpopup.h"

#include <QTimer>
#include <QMovie>
#include <QDesktopWidget>

#include "settings.h"
#include "systeminformation.h"

namespace dview {

const int QNotificationPopup::MoveAnimationDelayInMilliSeconds = 5000;

QNotificationPopup::QNotificationPopup(QWidget *parent)
 : QDialog(parent)
{
    setupUi(this);
    this->setWindowFlags(Qt::SubWindow | Qt::WindowStaysOnTopHint | Qt::FramelessWindowHint);
    
    setupOngoingOperationAnimation();
    setupTimers();
    setupHideAnimation();
    setupMoveAnimation();
    
    checkFadeOutEffectCanBeEnabled();

    
    
    this->layout()->setSizeConstraint(QLayout::SetFixedSize);

    
    
    this->installEventFilter(this);
    m_groupBox->installEventFilter(this);

    setHideDelay(5000);
    setHeadline(QString());
    setOngoingOperationText(QString());
}

QNotificationPopup::~QNotificationPopup()
{
}

void QNotificationPopup::setHeadline(const QString &text)
{
    m_headlineLabel->setText(text);
}

void QNotificationPopup::setOngoingOperationText(const QString &text)
{
    m_ongoingOperationLabel->setText(text);
}

void QNotificationPopup::showOngoingOperationAnimation()
{
    m_ongoingOperationAnimationMovie->start();
    m_progressAnimationLabel->show();
}

void QNotificationPopup::hideOngoingOperationAnimation()
{
    m_ongoingOperationAnimationMovie->stop();
    m_progressAnimationLabel->hide();
}

void QNotificationPopup::cancelTriggeredAnimations()
{
    m_hideDelayTimer->stop();
    m_hideAnimation.stop();

    m_moveAnimationDelayTimer->stop();
    m_moveAnimation.stop();
}

void QNotificationPopup::setHideDelay(int delayInMs)
{
    if (delayInMs < 0)
    {
        return;
    }
    
    m_hideDelayInMilliSeconds = delayInMs;
}

void QNotificationPopup::hideWithDelay()
{
    m_hideDelayTimer->start(m_hideDelayInMilliSeconds);
}

void QNotificationPopup::startMoveAnimation(bool delayed)
{
    int delay = 0;
    if (delayed)
    {
        delay = MoveAnimationDelayInMilliSeconds;
    }

    m_moveAnimationDelayTimer->start(delay);
}

bool QNotificationPopup::isMoveAnimationOnDelayPeriod()
{
    return m_moveAnimationDelayTimer->isActive();
}

void QNotificationPopup::showEvent(QShowEvent *)
{
    
    
    Settings settings;
    QWidget fakeMainWindow;

    settings.restoreGeometry(QString("geometry"), &fakeMainWindow);

    this->move(QApplication::desktop()->screenGeometry(&fakeMainWindow).center() - this->rect().center());

    startMoveAnimation(true);
}

bool QNotificationPopup::eventFilter(QObject *, QEvent *event)
{
    if (event->type() == QEvent::MouseButtonPress)
    {
        
        
        
        m_hideDelayTimer->stop();
        m_moveAnimationDelayTimer->stop(); 

        hideMe();
        return true;
    }
    else
    {
        return false;
    }
}

void QNotificationPopup::setupOngoingOperationAnimation()
{
    m_ongoingOperationAnimationMovie = new QMovie(this);
    m_ongoingOperationAnimationMovie->setFileName(":/images/animations/loader.gif");
    m_progressAnimationLabel->setMovie(m_ongoingOperationAnimationMovie);
    
    hideOngoingOperationAnimation();
}

void QNotificationPopup::setupTimers()
{
    m_hideDelayTimer = new QTimer(this);
    m_hideDelayTimer->setSingleShot(true);
    
    m_moveAnimationDelayTimer = new QTimer(this);
    m_moveAnimationDelayTimer->setSingleShot(true);
    
    connect(m_hideDelayTimer, SIGNAL(timeout()), SLOT(hideMe()));
    connect(m_moveAnimationDelayTimer, SIGNAL(timeout()), SLOT(runMoveAnimation()));
}

void QNotificationPopup::setupHideAnimation()
{
    m_hideAnimation.setTargetObject(this);
    m_hideAnimation.setPropertyName("windowOpacity");
    m_hideAnimation.setDuration(1000);
    m_hideAnimation.setEndValue(0.0);

    connect(&m_hideAnimation, SIGNAL(finished()), SLOT(finishHideAnimation()));
}

void QNotificationPopup::setupMoveAnimation()
{
    m_moveAnimation.setTargetObject(this);
    m_moveAnimation.setPropertyName("pos");
    m_moveAnimation.setDuration(2000);
    m_moveAnimation.setEasingCurve(QEasingCurve::OutQuint);
}

void QNotificationPopup::hideMe()
{
    if (m_fadeOutEffectCanBeEnabled)
    {
        runSmoothHideAnimation();
    }
    else
    {
        this->close();
    }
}

void QNotificationPopup::checkFadeOutEffectCanBeEnabled()
{
    
    m_fadeOutEffectCanBeEnabled = true;
    
    SystemInformation *systemInfo = SystemInformation::newInstance();
    if (systemInfo->isDesktopCompositionAvailable())
    {
        m_fadeOutEffectCanBeEnabled = systemInfo->isDesktopCompositionEnabled();
    }

    delete systemInfo;
}

void QNotificationPopup::runSmoothHideAnimation()
{
    if (m_hideAnimation.state() != QAbstractAnimation::Running)
    {
        m_hideAnimation.start();
    }
}

void QNotificationPopup::runMoveAnimation()
{
    if (m_moveAnimation.state() != QAbstractAnimation::Running)
    {
        
        m_moveAnimation.setEndValue(QApplication::desktop()->availableGeometry(this).bottomRight() - this->rect().bottomRight());
        m_moveAnimation.start();
    }
}

void QNotificationPopup::finishHideAnimation()
{
    this->hide();
    this->setWindowOpacity(1.0);
}

} 
