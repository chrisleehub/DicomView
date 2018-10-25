#ifndef DVIEWQABOUTDIALOG_H
#define DVIEWQABOUTDIALOG_H

#include "ui_qaboutdialogbase.h"

namespace dview {

 
                                   
  
                                                                                     
                                                                                   
  
class QAboutDialog : public QDialog, private Ui::QAboutDialogBase {
Q_OBJECT
public:
    explicit QAboutDialog(QWidget *parent = nullptr);
    virtual ~QAboutDialog();

public slots:
    
    void reject() override;

private slots:
    
    void crash();

    
    void onCloseButtonPressed();
    
    void onCloseButtonReleased();

private:
    
    QPushButton *m_crashButton;
    
    qint64 m_longClickStart;
    
    bool m_dontClose;

};

}

#endif
