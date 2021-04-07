#ifndef DVIEWERASERTOOL_H
#define DVIEWERASERTOOL_H

#include "tool.h"
#include "orthogonalplane.h"

namespace dview {

class Q2DViewer;
class DrawerPolygon;
class DrawerPrimitive;

 
                                                           
                                                                                                          
                                                                                                               
                                                              
   
class EraserTool : public Tool {
Q_OBJECT
public:
    
    enum { StartClick, None };

    explicit EraserTool(QViewer *viewer, QObject *parent = nullptr);
    ~EraserTool() override;

    void handleEvent(unsigned long eventID) override;

private:
    
    void startEraserAction();

    
    void drawAreaOfErasure();

    
    void erasePrimitive();

    
    
    
    
    
    
    DrawerPrimitive* getErasablePrimitive(double point[3], const OrthogonalPlane &view, int slice);

private slots:
    
    void reset();

private:
    
    Q2DViewer *m_2DViewer;

    
    int m_state;

    
    double m_startPoint[3];

    
    double m_endPoint[3];

    
    DrawerPolygon *m_polygon;
};

}

#endif
