#ifndef DVIEWTOOLPROXY_H
#define DVIEWTOOLPROXY_H

#include <QObject>
#include <QMap>


class QString;

namespace dview {


class Tool;
class ToolData;

 
                                                                                                                         
                          
                                         
                                                             
                                                           
                                                        
                                                 
   
class ToolProxy : public QObject {
Q_OBJECT
public:
    ToolProxy(QObject *parent = 0);
    ~ToolProxy();

    
    
    
    void addTool(Tool *tool);

    
    
    
    bool removeTool(const QString &toolName);

    
    void removeAllTools();

    
    
    
    bool isToolActive(const QString &toolName);

    
    
    
    Tool* getTool(const QString &toolName);

public slots:
    
    void forwardEvent(unsigned long eventID);

private:
     
     
    QMap<QString, Tool*> m_toolsMap;

    
    QMap<QString, ToolData*> m_persistentToolDataRepository;

};

}

#endif
