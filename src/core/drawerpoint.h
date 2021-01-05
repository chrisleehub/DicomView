#ifndef DVIEWDRAWERPOINT_H
#define DVIEWDRAWERPOINT_H

#include "drawerprimitive.h"

#include <QVector>

class vtkSphereSource;
class vtkActor;
class vtkPolyDataMapper;

namespace dview {

 
                     
   
class DrawerPoint : public DrawerPrimitive {
Q_OBJECT
public:
    DrawerPoint(QObject *parent = 0);
    ~DrawerPoint();

    
    void setPosition(double point[3]);
    void setPosition(QVector<double> point);

    
    void setRadius(double radius);

    vtkProp* getAsVtkProp();

    void getBounds(double bounds[6]);

    
    double getDistanceToPoint(double *point3D, double closestPoint[3]);

public slots:
    void update();

protected slots:
    void updateVtkProp();

private:
    
    void updateVtkActorProperties();

private:
    
    double m_position[3];

    
    double m_pointRadius;

    
    vtkActor *m_pointActor;

    
    vtkSphereSource *m_pointSphere;

    
    vtkPolyDataMapper *m_pointMapper;
};

}

#endif
