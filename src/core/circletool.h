#ifndef DVIEWCIRCLETOOL_H
#define DVIEWCIRCLETOOL_H

#include "tool.h"

#include "vector3.h"

#include <QPointer>

namespace dview {

class DrawerPolygon;
class Q2DViewer;

 
                                                        
  
class CircleTool : public Tool {

    Q_OBJECT

public:

    explicit CircleTool(QViewer *viewer, QObject *parent = nullptr);
    ~CircleTool() override;

    
    virtual void handleEvent(unsigned long eventId) override;

private:

    
    void startDrawing();
    
    void endDrawing();
    
    void abortDrawing();
    
    void updateCircle();
    
    void getEndPoint();
    
    void updatePolygonPoints();
    
    Vector3 getCenter() const;
    
    void equalizeDepth();

private slots:

    
    void initialize();

private:

    
    Q2DViewer *m_2DViewer;
    
    QPointer<DrawerPolygon> m_circle;
    
    bool m_isDrawing;
    
    Vector3 m_startPoint;
    
    Vector3 m_endPoint;

};

}

#endif
