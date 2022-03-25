 
                                                
                                                                               
                                                          
 

#ifndef DVIEWSTATSWATCHER_H
#define DVIEWSTATSWATCHER_H

#include <QObject>


class QAbstractButton;
class QAbstractSlider;
class QAction;
class QMenu;

namespace dview {
class StatsWatcher : public QObject {
Q_OBJECT
public:
    StatsWatcher(QObject *parent = 0);
    StatsWatcher(const QString &context, QObject *parent = 0);
    ~StatsWatcher();

    
    void addClicksCounter(QAbstractButton *button);

    
    
    void addTriggerCounter(QMenu *menu);

    
    void addSliderObserver(QAbstractSlider *slider);

    
    static void log(const QString &message);

private slots:
    
    
    
    
    void registerClick(bool checked);

    
    void registerActionTrigger(QAction *action);

    
    void registerSliderAction(int action = 10);

private:
    
    QString m_context;

    
    bool m_registerLogs;
};

} 

#endif
