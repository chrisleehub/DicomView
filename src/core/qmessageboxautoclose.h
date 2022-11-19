#ifndef DVIEWQMESSAGEBOXAUTOCLOSE_H
#define DVIEWQMESSAGEBOXAUTOCLOSE_H

#include <QMessageBox>
#include <QTimer>
#include <QPushButton>

namespace dview {

 
                                                                                                                                                                              
                                                                                                                                                               
 

class QMessageBoxAutoClose: public QMessageBox
{
Q_OBJECT
public:
    QMessageBoxAutoClose(int secondsToAutoClose, QWidget *parent = 0);
    QMessageBoxAutoClose(int secondsToAutoClose, Icon icon, const QString & title, const QString & text, StandardButtons buttons = NoButton, QWidget * parent = 0,
                         Qt::WindowFlags flags = Qt::Dialog | Qt::MSWindowsFixedSizeDialogHint);


    
    
    void setButtonToShowAutoCloseTimer(QPushButton *buttonToShowTimer);

protected:
    
    void showEvent(QShowEvent *event);

    
    void hideEvent(QHideEvent *event);

private:
    
    void initialize(int secondsToAutoClose);

    
    void updateButtonTextWithSecondsToClose();

private slots:
    
    void closeQMessageBox();

    
    void refreshTimerButtonText();

private:
    
    int m_sencondsToAutoClose;
    
    int m_secondsLeftToShowInButton;

    
    QAbstractButton *m_buttonToShowTimer;

    
    QString m_originalTextButtonToShowTimer;

    
    QTimer m_timerToCloseQMessageBox;

    
    QTimer m_timerToRefreshButtonText;
};
}

#endif 
