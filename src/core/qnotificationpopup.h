#ifndef DVIEWQQNOTIFICATIONPOPUP_H
#define DVIEWQQNOTIFICATIONPOPUP_H

#include <QDialog>
#include <QPropertyAnimation>
#include "ui_qnotificationpopupbase.h"

namespace dview {
 
                                     
   
class QNotificationPopup : public QDialog, private Ui::QNotificationPopupBase {
Q_OBJECT
public:
    QNotificationPopup(QWidget *parent = 0);
    ~QNotificationPopup();

    
    void setHeadline(const QString &text);
    void setOngoingOperationText(const QString &text);

    
    void showOngoingOperationAnimation();
    void hideOngoingOperationAnimation();
    
    
    void cancelTriggeredAnimations();
    
    
    
    void setHideDelay(int delayInMs);

    
    void hideWithDelay();

    
    
    void startMoveAnimation(bool delayed = false);
    
    
    bool isMoveAnimationOnDelayPeriod();

protected:
    
    void showEvent(QShowEvent *);

    
    bool eventFilter(QObject *obj, QEvent *event);

private:
    void setupOngoingOperationAnimation();
    void setupTimers();
    void setupHideAnimation();
    void setupMoveAnimation();
    
    
    void checkFadeOutEffectCanBeEnabled();

private slots:
    
    void hideMe();

    
    void runSmoothHideAnimation();
    
    
    void runMoveAnimation();

    
    void finishHideAnimation();

private:
    
    QTimer *m_hideDelayTimer;
    QTimer *m_moveAnimationDelayTimer;
    
    
    int m_hideDelayInMilliSeconds;
    
    
    static const int MoveAnimationDelayInMilliSeconds;

    
    QPropertyAnimation m_hideAnimation;
    QPropertyAnimation m_moveAnimation;

    
    QMovie *m_ongoingOperationAnimationMovie;

    
    bool m_fadeOutEffectCanBeEnabled;
};

} 

#endif
