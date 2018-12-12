#ifndef DVIEWELLIPTICALROITOOL_H
#define DVIEWELLIPTICALROITOOL_H

#include "roitool.h"

namespace dview {

class Q2DViewer;
class DrawerText;

 
                                                             
   
class EllipticalROITool : public ROITool {
Q_OBJECT
public:
    explicit EllipticalROITool(QViewer *viewer, QObject *parent = nullptr);
    ~EllipticalROITool() override;

    void handleEvent(long unsigned eventID) override;

protected:
    void setTextPosition(DrawerText *text) override;

private:
    
    enum { Ready, FirstPointFixed };

    
    void handlePointAddition();

    
    void simulateEllipse();

    
    void computeEllipseCentre(double centre[3]);

    
    void updatePolygonPoints();

    
    void closeForm();

    
    void deleteTemporalRepresentation();

    
    void equalizeDepth();

private slots:
    
    void initialize();

private:
    
    double m_firstPoint[3];
    double m_secondPoint[3];

    
    int m_state;
};

}

#endif
