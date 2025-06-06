// note: reviewed
﻿#ifndef DVIEWTOOLREGISTRY_H
#define DVIEWTOOLREGISTRY_H

#include <QObject>
#include <QMap>
#include <QPair>

class QAction;

namespace dview {

class Tool;
class QViewer;

 
                                          
   
class ToolRegistry : public QObject {
Q_OBJECT
public:
    ToolRegistry(QObject *parent = 0);
    ~ToolRegistry();

    
    
    
    Tool* getTool(const QString &toolName, QViewer *viewer);

    
    
    
    QAction* getToolAction(const QString &toolName);

    
    
    
    
    QPair<QAction*, QString> getActionToolPair(const QString &actionToolName);
};

}

#endif
