#ifndef DVIEWPATIENTBROWSERMENUEXTENDEDINFO_H
#define DVIEWPATIENTBROWSERMENUEXTENDEDINFO_H

#include <QFrame>

class QVBoxLayout;

namespace dview {

class PatientBrowserMenuExtendedItem;

 
                                                                      
   
class PatientBrowserMenuExtendedInfo : public QFrame {
Q_OBJECT
public:
    PatientBrowserMenuExtendedInfo(QWidget *parent = 0);
    ~PatientBrowserMenuExtendedInfo();

    
    bool event(QEvent *event);

    
    void setItems(const QList<PatientBrowserMenuExtendedItem *> &items);

signals:
    
    void closed();

private:
    
    void clearLayout(QLayout *layout, bool deleteWidgets = true);

private:
    
    QVBoxLayout *m_layout;
};

}

#endif
