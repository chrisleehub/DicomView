#ifndef DVIEWSYNCACTIONSCONFIGURATIONMENU_H
#define DVIEWSYNCACTIONSCONFIGURATIONMENU_H

#include <QMenu>
#include <QAction>

namespace dview {

class SyncActionsConfiguration;
class SyncActionMetaData;

 
                                                                                          
  
class SyncActionsConfigurationMenu : public QMenu {
Q_OBJECT
public:
    SyncActionsConfigurationMenu(SyncActionsConfiguration *config, QWidget *parent = 0);
    ~SyncActionsConfigurationMenu();

private:
    
    QAction* getQAction(const SyncActionMetaData &syncActionMetaData);

private slots:
    
    void toggled(const QString &name);

private:
    
    SyncActionsConfiguration *m_syncActionsConfig;

    
    QMap<SyncActionMetaData, QAction*> m_syncActionsMap;
};

} 

#endif
