#ifndef DVIEWTOOL_H
#define DVIEWTOOL_H

#include <QObject>

namespace dview {

class ToolConfiguration;
class ToolData;
class QViewer;
class Q2DViewer;

 
                                     
   
class Tool : public QObject {
Q_OBJECT
public:
    explicit Tool(QViewer *viewer, QObject *parent = nullptr);
    ~Tool() override;

    
    
    virtual void setConfiguration(ToolConfiguration *configuration);

    
    
    ToolConfiguration* getConfiguration() const;

    
    
    virtual void setToolData(ToolData *data);

    
    
    
    virtual ToolData* getToolData() const;

    
    
    
    
    
    
    
    bool hasSharedData() const;

    
    bool hasPersistentData() const;

    
    QString toolName();

    
    virtual void handleEvent(unsigned long eventID);

protected:
    
    QViewer *m_viewer;

    
    ToolConfiguration *m_toolConfiguration;

    
    ToolData *m_toolData;

    
    bool m_hasSharedData;

    
    QString m_toolName;

    
    bool m_hasPersistentData;
};

}

#endif
