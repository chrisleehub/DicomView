#ifndef DVIEWDRAWERCROSSHAIR_H
#define DVIEWDRAWERCROSSHAIR_H

#include "drawerprimitive.h"


class vtkPropAssembly;

namespace dview {

class DrawerLine;

 
                                                                                   
   
class DrawerCrossHair : public DrawerPrimitive {
Q_OBJECT
public:
    DrawerCrossHair(QObject *parent = 0);
    ~DrawerCrossHair();

    
    void setCentrePoint(double x, double y, double z);

    vtkPropAssembly* getAsVtkPropAssembly();

    vtkProp* getAsVtkProp();

    double getDistanceToPoint(double *point3D, double closestPoint[3]);

    void getBounds(double bounds[6]);

    void setVisibility(bool visible);

public slots:
    void update();

protected slots:
    void updateVtkProp();

private:
    
    void updateVtkActorProperties();

private:
    
    double m_centrePoint[3];

    
    DrawerLine *m_lineUp;
    DrawerLine *m_lineDown;
    DrawerLine *m_lineLeft;
    DrawerLine *m_lineRight;

    
    vtkCoordinate *m_worldCoordinate;
    vtkPropAssembly *m_vtkPropAssembly;
};

}

#endif
