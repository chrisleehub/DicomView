#ifndef DVIEW_QMRUSORTEDTOOLBUTTONWITHMENU_H
#define DVIEW_QMRUSORTEDTOOLBUTTONWITHMENU_H

#include <QToolButton>

namespace dview {

 
                                                                                                                                                               
                                                                                                                                                               
                                        
  
class QMruSortedToolButtonWithMenu : public QToolButton
{
    Q_OBJECT

public:
    explicit QMruSortedToolButtonWithMenu(QWidget *parent = 0);

    
    
    
    
    void addAction(QAction *action);
    
    void addActions(const QList<QAction*> &actions);
    
    QList<QAction*> actions() const;
    
    bool hasAction(QAction *action) const;

public slots:
    
    void setDefaultAction(QAction *action);

};

} 

#endif 
