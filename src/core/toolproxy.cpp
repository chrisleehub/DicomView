#include "toolproxy.h"
#include "tool.h"
#include "tooldata.h"
#include <QStringList>

namespace dview {

ToolProxy::ToolProxy(QObject *parent)
 : QObject(parent)
{
}

ToolProxy::~ToolProxy()
{
    removeAllTools();
    m_persistentToolDataRepository.clear();
}

void ToolProxy::addTool(Tool *tool)
{
    if (!m_toolsMap.contains(tool->toolName()))
    {
        m_toolsMap.insert(tool->toolName(), tool);
        
        if (tool->hasPersistentData())
        {
            
            ToolData *persistentData = m_persistentToolDataRepository.value(tool->toolName());
            if (persistentData)
            {
                
                tool->setToolData(persistentData);
            }
            else
            {
                
                
                m_persistentToolDataRepository[tool->toolName()] = tool->getToolData();
            }
        }
    }
    else
    {
        delete tool;
    }
}

bool ToolProxy::removeTool(const QString &toolName)
{
    bool ok = false;
    if (m_toolsMap.contains(toolName))
    {
        
        Tool *tool = m_toolsMap.take(toolName);
        delete tool;
        ok = true;
    }
    return ok;
}

void ToolProxy::removeAllTools()
{
    QStringList toolsList = m_toolsMap.keys();
    foreach (const QString &toolName, toolsList)
    {
        Tool *tool = m_toolsMap.take(toolName);
        delete tool;
    }
}

bool ToolProxy::isToolActive(const QString &toolName)
{
    return m_toolsMap.contains(toolName);
}

Tool* ToolProxy::getTool(const QString &toolName)
{
    Tool *tool = 0;
    if (m_toolsMap.contains(toolName))
    {
        tool = m_toolsMap.value(toolName);
    }

    return tool;
}

void ToolProxy::forwardEvent(unsigned long eventID)
{
    
    QList<Tool*> toolsList = m_toolsMap.values();

    foreach (Tool *tool, toolsList)
    {
        tool->handleEvent(eventID);
    }
}

}
