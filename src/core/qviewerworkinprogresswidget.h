// note: reviewed
﻿#ifndef DVIEWQVIEWERWORKINPROGRESSWIDGET_H
#define DVIEWQVIEWERWORKINPROGRESSWIDGET_H

#include "ui_qviewerworkinprogresswidget.h"

class QMovie;

namespace dview {

 
                                                                                                     
                                                                                        
                                                                                                           
           
   

class QViewerWorkInProgressWidget : public QWidget, private Ui::QViewerWorkInProgressWidget {
Q_OBJECT
public:
    explicit QViewerWorkInProgressWidget(QWidget *parent = 0);

    
    void setTitle(const QString &text);

    
    void showError(const QString &errorText);

    
    void reset();

public slots:
    
    void updateProgress(int progress);

protected:
    
    
    virtual void showEvent(QShowEvent *event);
    virtual void hideEvent(QHideEvent *event);

private:
    
    void resetProgressWidgets();

private:
    QMovie *m_progressBarAnimation;
};

} 

#endif 
