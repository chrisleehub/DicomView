#ifndef DVIEWDRAWERLINE_H
#define DVIEWDRAWERLINE_H

#include "drawerprimitive.h"

class vtkLineSource;
class vtkActor2D;
class vtkPolyDataMapper2D;
class vtkPropAssembly;

namespace dview {

 
                                    
   
class DrawerLine : public DrawerPrimitive {
Q_OBJECT
public:
    DrawerLine(QObject *parent = 0);
    ~DrawerLine();

    
    void setFirstPoint(double point[3]);
    void setFirstPoint(double x, double y, double z);

    
    void setSecondPoint(double point[3]);
    void setSecondPoint(double x, double y, double z);

    vtkProp* getAsVtkProp();

    
    double* getFirstPoint();

    
    double* getSecondPoint();

    
    double getDistanceToPoint(double *point3D, double closestPoint[3]);

    void getBounds(double bounds[6]);

public slots:
    void update();

protected slots:
    void updateVtkProp();

private:
    
    void updateVtkActorProperties();

private:
    
    double m_firstPoint[3];

    
    double m_secondPoint[3];

    
    vtkLineSource *m_vtkLineSource;
    vtkActor2D *m_vtkActor;
    vtkActor2D *m_vtkBackgroundActor;
    vtkPolyDataMapper2D *m_vtkMapper;

    
    vtkPropAssembly *m_vtkPropAssembly;
};

}

#endif
