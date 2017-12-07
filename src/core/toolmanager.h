#ifndef DVIEWTOOLMANAGER_H
#define DVIEWTOOLMANAGER_H

#include <QObject>
#include <QMultiMap>
#include <QPair>

class QAction;
class QActionGroup;

namespace dview {

class QViewer;
class ToolConfiguration;
class ToolRegistry;
class ToolData;

 
                                                                                                              
                                                                                                                      
   
class ToolManager : public QObject {
Q_OBJECT
public:
    ToolManager(QObject *parent = 0);
    ~ToolManager();

    
    
    
    void setViewerTools(QViewer *viewer, const QStringList &toolsList);

    
    
    
    
    
    
    void setViewerTool(QViewer *viewer, const QString &toolName, ToolConfiguration *configuration = 0);

    
    
    
    
    
    void setupRegisteredTools(QViewer *viewer);

    
    
    
    
    
    void removeViewerTool(QViewer *viewer, const QString &toolName);

    
    
    
    
    
    QAction* registerTool(const QString &toolName);

    
    
    
    
    QAction* getRegisteredToolAction(const QString &toolName);

    
    QStringList getRegisteredToolsList() const;

    
    
    
    void triggerTools(const QStringList &toolsList);
    void triggerTool(const QString &toolName);

    
    
    
    
    
    void addExclusiveToolsGroup(const QString &groupName, const QStringList &tools);

    
    
    
    
    
    QAction* registerActionTool(const QString &actionToolName);

    
    
    
    void enableActionTools(QViewer *viewer, const QStringList &actionToolsList);
    void disableActionTools(QViewer *viewer, const QStringList &actionToolsList);

    
    
    void enableRegisteredActionTools(QViewer *viewer);
    void disableRegisteredActionTools(QViewer *viewer);

public slots:
    
    
    
    
    void disableAllToolsTemporarily();

    
    
    
    void undoDisableAllToolsTemporarily();

    
    
    void activateTool(const QString &toolName);
    void deactivateTool(const QString &toolName);

private slots:
    
    
    
    
    void triggeredToolAction(const QString &toolName);

    
    
    
    void refreshConnections();

    
    
    void unregisterViewer(QObject *viewer);

private:
    
    ToolRegistry *m_toolRegistry;

    
    typedef QPair<QViewer*, ToolConfiguration*> ViewerToolConfigurationPairType;

    
    
    
    QMultiMap<QString, ViewerToolConfigurationPairType> m_toolViewerMap;

    
    QMap<QString, QActionGroup*> m_toolsGroups;

    
    QMap<QString, ToolData*> m_sharedToolDataRepository;

    
    QMap<QString, QAction*> m_toolsActionsRegistry;

    
    QMap<QString, QPair<QAction*, QString> > m_actionToolRegistry;
};

}

#endif
