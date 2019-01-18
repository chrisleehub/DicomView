#include "toolmanager.h"
#include "toolregistry.h"
#include "tooldata.h"
#include "toolproxy.h"

#include "toolconfiguration.h"
#include "tool.h"
#include "qviewer.h"
#include "logging.h"

#include <QStringList>
#include <QAction>
#include <QActionGroup>

namespace dview {

ToolManager::ToolManager(QObject *parent)
 : QObject(parent)
{
    
    
    m_toolRegistry = new ToolRegistry(this);
}

ToolManager::~ToolManager()
{
}

void ToolManager::setViewerTools(QViewer *viewer, const QStringList &toolsList)
{
    
    connect(viewer, SIGNAL(destroyed(QObject*)), SLOT(unregisterViewer(QObject*)));
    ViewerToolConfigurationPairType pair;
    pair.first = viewer;
    pair.second = NULL;
    foreach (const QString &toolName, toolsList)
    {
        m_toolViewerMap.insert(toolName, pair);
    }
    
    refreshConnections();
}

void ToolManager::setupRegisteredTools(QViewer *viewer)
{
    setViewerTools(viewer, getRegisteredToolsList());
}

void ToolManager::setViewerTool(QViewer *viewer, const QString &toolName, ToolConfiguration *configuration)
{
    
    connect(viewer, SIGNAL(destroyed(QObject*)), SLOT(unregisterViewer(QObject*)));
    ViewerToolConfigurationPairType pair;
    pair.first = viewer;
    pair.second = configuration;
    m_toolViewerMap.insert(toolName, pair);
    
    refreshConnections();
}

void ToolManager::removeViewerTool(QViewer *viewer, const QString &toolName)
{
    QMutableMapIterator<QString, ViewerToolConfigurationPairType> mapIterator(m_toolViewerMap);
    bool found = false;
    while (mapIterator.hasNext() && !found)
    {
        mapIterator.next();
        if (mapIterator.key() == toolName)
        {
            ViewerToolConfigurationPairType pair = mapIterator.value();
            if (pair.first == viewer)
            {
                found = true;
                
                viewer->getToolProxy()->removeTool(toolName);
                
                
                
                if (pair.second)
                {
                    
                    delete pair.second;
                }
                
                mapIterator.remove();
            }
        }
    }
}

void ToolManager::addExclusiveToolsGroup(const QString &groupName, const QStringList &tools)
{
    QActionGroup *actionGroup = 0;
    if (m_toolsGroups.find(groupName) != m_toolsGroups.end())
    {
        
        actionGroup = m_toolsGroups.take(groupName);
    }
    else
    {
        actionGroup = new QActionGroup(this);
        actionGroup->setExclusive(true);
    }
    
    m_toolsGroups.insert(groupName, actionGroup);
    
    foreach (const QString &toolName, tools)
    {
        
        QAction *toolAction = getRegisteredToolAction(toolName);
        if (toolAction)
        {
            actionGroup->addAction(toolAction);
        }
        else
        {
            DEBUG_LOG(QString("No tenim registrada cap Action per la tool ") + toolName);
        }
    }
    
    
    connect(actionGroup, SIGNAL(triggered(QAction*)), SLOT(refreshConnections()));
}

QAction* ToolManager::registerActionTool(const QString &actionToolName)
{
    QPair<QAction*, QString> pair;
    
    if (!m_actionToolRegistry.contains(actionToolName))
    {
        pair = m_toolRegistry->getActionToolPair(actionToolName);
        m_actionToolRegistry.insert(actionToolName, pair);
    }
    
    else
    {
        pair = m_actionToolRegistry.value(actionToolName);
    }

    return pair.first;
}

void ToolManager::triggerTools(const QStringList &toolsList)
{
    foreach (const QString &toolName, toolsList)
    {
        triggerTool(toolName);
    }
}

void ToolManager::triggerTool(const QString &toolName)
{
    if (m_toolsActionsRegistry.contains(toolName))
    {
        m_toolsActionsRegistry.value(toolName)->trigger();
    }
}

void ToolManager::enableActionTools(QViewer *viewer, const QStringList &actionToolsList)
{
    QPair<QAction*, QString> pair;
    foreach (const QString &actionToolName, actionToolsList)
    {
        pair = m_actionToolRegistry.value(actionToolName);
        connect(pair.first, SIGNAL(triggered()), viewer, qPrintable(pair.second));
    }
}

void ToolManager::disableActionTools(QViewer *viewer, const QStringList &actionToolsList)
{
    QPair<QAction*, QString> pair;
    foreach (const QString &actionToolName, actionToolsList)
    {
        pair = m_actionToolRegistry.value(actionToolName);
        disconnect(pair.first, SIGNAL(triggered()), viewer, 0);
    }
}

void ToolManager::enableRegisteredActionTools(QViewer *viewer)
{
    enableActionTools(viewer, m_actionToolRegistry.keys());
}

void ToolManager::disableRegisteredActionTools(QViewer *viewer)
{
    disableActionTools(viewer, m_actionToolRegistry.keys());
}

void ToolManager::disableAllToolsTemporarily()
{
    QStringList toolsList = m_toolViewerMap.uniqueKeys();
    foreach (const QString &toolName, toolsList)
    {
        deactivateTool(toolName);
    }
}

void ToolManager::undoDisableAllToolsTemporarily()
{
    refreshConnections();
}

void ToolManager::activateTool(const QString &toolName)
{
    
    
    QList<ViewerToolConfigurationPairType> viewerConfigList = m_toolViewerMap.values(toolName);

    ToolData *data = m_sharedToolDataRepository.value(toolName);
    
    QViewer *viewer;
    ToolConfiguration *configuration;
    foreach (const ViewerToolConfigurationPairType &pair, viewerConfigList)
    {
        viewer = pair.first;
        configuration = pair.second;
        Tool *tool = 0;

        
        if (!viewer->getToolProxy()->isToolActive(toolName))
        {
            
            
            tool = m_toolRegistry->getTool(toolName, viewer);
            
            if (configuration)
            {
                tool->setConfiguration(configuration);
            }
            
            viewer->getToolProxy()->addTool(tool);
            
            if (tool->hasSharedData())
            {
                
                if (!data)
                {
                    data = tool->getToolData();
                    m_sharedToolDataRepository[toolName] = data;
                }
                else
                {
                    
                    tool->setToolData(data);
                }
            }
        }
    }
}

void ToolManager::deactivateTool(const QString &toolName)
{
    QList<ViewerToolConfigurationPairType> viewerConfigList = m_toolViewerMap.values(toolName);

    foreach (const ViewerToolConfigurationPairType &pair, viewerConfigList)
    {
        
        QViewer *viewer = pair.first;
        
        viewer->getToolProxy()->removeTool(toolName);
    }
    
    m_sharedToolDataRepository.remove(toolName);
}

void ToolManager::triggeredToolAction(const QString &toolName)
{
    
    
    QAction *toolAction = getRegisteredToolAction(toolName);
    if (toolAction)
    {
        
        if (toolAction->isChecked())
        {
            activateTool(toolName);
        }
        else
        {
            deactivateTool(toolName);
        }
    }
    else
    {
        DEBUG_LOG(QString("No hi ha cap tool Action per la tool anomenada: ") + toolName);
    }
}

QAction* ToolManager::getRegisteredToolAction(const QString &toolName)
{
    QAction *toolAction = 0;
    if (m_toolsActionsRegistry.contains(toolName))
    {
        
        toolAction = m_toolsActionsRegistry.value(toolName);
    }
    return toolAction;
}

QAction* ToolManager::registerTool(const QString &toolName)
{
    QAction *toolAction;
    if (m_toolsActionsRegistry.contains(toolName))
    {
        
        toolAction = m_toolsActionsRegistry.value(toolName);
    }
    else
    {
        
        toolAction = m_toolRegistry->getToolAction(toolName);
        connect(toolAction, &QAction::triggered, this, [=] { triggeredToolAction(toolName); });
        m_toolsActionsRegistry.insert(toolName, toolAction);
    }
    
    return toolAction;
}

QStringList ToolManager::getRegisteredToolsList() const
{
    return m_toolsActionsRegistry.uniqueKeys();
}

void ToolManager::refreshConnections()
{
    QStringList toolsList = getRegisteredToolsList();
    foreach (const QString &tool, toolsList)
    {
        triggeredToolAction(tool);
    }
}

void ToolManager::unregisterViewer(QObject *viewer)
{
    
    QMutableMapIterator<QString, ViewerToolConfigurationPairType> mapIterator(m_toolViewerMap);
    while (mapIterator.hasNext())
    {
        mapIterator.next();
        ViewerToolConfigurationPairType pair = mapIterator.value();
        if (pair.first == viewer)
        {
            
            mapIterator.remove();
        }
    }
}

}
