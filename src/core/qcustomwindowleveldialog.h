// note: reviewed
﻿#ifndef DVIEWQCUSTOMWINDOWLEVELDIALOG_H
#define DVIEWQCUSTOMWINDOWLEVELDIALOG_H

#include "ui_qcustomwindowleveldialogbase.h"

namespace dview {

 
                                                                   
   
class QCustomWindowLevelDialog : public QDialog, private Ui::QCustomWindowLevelDialogBase {
Q_OBJECT
public:
    QCustomWindowLevelDialog(QDialog *parent = 0);

    ~QCustomWindowLevelDialog();

public slots:
    
    void setDefaultWindowLevel(double window, double level);

signals:
    
    void windowLevel(double window, double level);

private:
    
    void createConnections();

private slots:
    
    void confirmWindowLevel();

};

}

#endif
