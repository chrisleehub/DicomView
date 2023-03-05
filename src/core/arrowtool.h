#ifndef DVIEW_ARROWTOOL_H
#define DVIEW_ARROWTOOL_H

#include "tool.h"

#include <QPointer>

namespace dview {

class DrawerArrow;
class Q2DViewer;

 
                                                      
  
class ArrowTool : public Tool
{
    Q_OBJECT

public:
    explicit ArrowTool(QViewer *viewer, QObject *parent = nullptr);
    ~ArrowTool() override;

    void handleEvent(unsigned long eventId) override;

private slots:
    
    void initialize();

private:
    void onClick();
    void onMouseMove();
    void onKeyPress();

    
    void equalizeDepth();

private:
    
    Q2DViewer *m_2DViewer;
    
    QPointer<DrawerArrow> m_arrow;
    
    bool m_drawing;
};

} 

#endif 
