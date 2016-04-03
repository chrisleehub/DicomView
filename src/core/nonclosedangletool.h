#ifndef DVIEWNONCLOSEDANGLETOOL_H
#define DVIEWNONCLOSEDANGLETOOL_H

#include "tool.h"
#include <QPointer>

namespace dview {

class Q2DViewer;
class DrawerLine;
class DrawerText;

 
                            
   
class NonClosedAngleTool : public Tool {
Q_OBJECT
public:
    
    enum { None, FirstLineFixed, SecondLineFixed };

    explicit NonClosedAngleTool(QViewer *viewer, QObject *parent = nullptr);
    ~NonClosedAngleTool() override;

    void handleEvent(long unsigned eventID) override;

private:
    
    
    void handlePointAddition();

    
    void annotateLinePoints();

    
    void handleLineDrawing();

    
    void simulateLine(DrawerLine *line);

    
    void computeAngle();

    
    void placeText(double *firstLineVertex, double *secondLineVertex, DrawerText *angleText);

    
    void deleteTemporalRepresentation();

    
    void equalizeDepth();

private slots:
    
    void initialize();

private:
    
    enum { NoPoints, FirstPoint };

    
    Q2DViewer *m_2DViewer;

    
    QPointer<DrawerLine> m_firstLine;

    
    QPointer<DrawerLine> m_secondLine;

    
    QPointer<DrawerLine> m_middleLine;

    
    int m_state;

    
    int m_lineState;
};

}

#endif
