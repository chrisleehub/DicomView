// note: reviewed
﻿#ifndef DVIEWPATIENTBROWSERMENUEXTENDEDITEM_H
#define DVIEWPATIENTBROWSERMENUEXTENDEDITEM_H

#include <QWidget>
#include <QLabel>

namespace dview {

 
                                                                                              
   
class PatientBrowserMenuExtendedItem : public QFrame {
Q_OBJECT
public:
    PatientBrowserMenuExtendedItem(QWidget *parent = 0);
    ~PatientBrowserMenuExtendedItem();

    void setPixmap(const QPixmap &pixmap);
    void setText(const QString &text);

private:
    
    void createInitialWidget();

private:
    
    QLabel *m_text;

    
    QLabel *m_icon;
};

}

#endif
