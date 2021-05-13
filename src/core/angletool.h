#ifndef DVIEWANGLETOOL_H
#define DVIEWANGLETOOL_H

#include "tool.h"
#include <QPointer>

namespace dview {

class Q2DViewer;
class DrawerPolyline;
class DrawerText;

 
                            
   
class AngleTool : public Tool {
Q_OBJECT
public:
    
    enum { CenterFixed, FirstPointFixed, None };

    explicit AngleTool(QViewer *viewer, QObject *parent = nullptr);
    ~AngleTool() override;

    void handleEvent(long unsigned eventID) override;

private:

    
    void annotateFirstPoint();

    
    
    void handlePointAddition();

    
    void simulateCorrespondingSegmentOfAngle();

    
    
    void drawCircle();

    
    void fixFirstSegment();

    
    void finishDrawing();

    
    void placeText(DrawerText *angleText);

    
    void deleteTemporalRepresentation();

    
    void equalizeDepth();

private slots:
    
    void initialize();

private:
    
    Q2DViewer *m_2DViewer;

    
    QPointer<DrawerPolyline> m_mainPolyline;

    
    QPointer<DrawerPolyline> m_circlePolyline;

    
    int m_state;

    
    double m_currentAngle;
};

}

#endif
