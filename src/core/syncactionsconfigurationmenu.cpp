#include "syncactionsconfigurationmenu.h"

#include "signaltosyncactionmapperfactory.h"
#include "syncactionsconfiguration.h"
#include "syncactionmetadata.h"

namespace dview {

SyncActionsConfigurationMenu::SyncActionsConfigurationMenu(SyncActionsConfiguration *config, QWidget *parent)
 : QMenu(parent)
{
    Q_ASSERT(config);
    
    m_syncActionsConfig = config;
    
    foreach (const SyncActionMetaData &syncActionMetaData, SignalToSyncActionMapperFactory::instance()->getFactoryIdentifiersList())
    {
        
        QAction *enableSyncAction = getQAction(syncActionMetaData);

        
        addAction(enableSyncAction);
        
        
        m_syncActionsMap.insert(syncActionMetaData, enableSyncAction);
        connect(enableSyncAction, &QAction::toggled, [=] { this->toggled(syncActionMetaData.getName()); });
    }
}

SyncActionsConfigurationMenu::~SyncActionsConfigurationMenu()
{
}

QAction* SyncActionsConfigurationMenu::getQAction(const SyncActionMetaData &syncActionMetaData)
{
    QAction *qaction = new QAction(this);
    qaction->setCheckable(true);
    qaction->setText(syncActionMetaData.getUserInterfaceName());
    qaction->setChecked(m_syncActionsConfig->isSyncActionEnabled(syncActionMetaData));

    return qaction;
}

void SyncActionsConfigurationMenu::toggled(const QString &name)
{
    QMapIterator<SyncActionMetaData, QAction*> iterator(m_syncActionsMap);
    
    while (iterator.hasNext())
    {
        iterator.next();
        SyncActionMetaData currentSyncAction = iterator.key();
        if (currentSyncAction.getName() == name)
        {
            QAction *menuAction = iterator.value();
            m_syncActionsConfig->enableSyncAction(iterator.key(), menuAction->isChecked());
            
            iterator.toBack();
        }
    }
}

} 
