#ifndef DVIEWDRAWERPOLYLINE_H
#define DVIEWDRAWERPOLYLINE_H

#include "drawerprimitive.h"
#include <QVector>

class vtkPolyData;
class vtkPoints;
class vtkCellArray;
class vtkActor2D;
class vtkPropAssembly;

namespace dview {

class StipplingVtkOpenGLPolyDataMapper2D;

 
                                     
   
class DrawerPolyline : public DrawerPrimitive {
Q_OBJECT
public:
    DrawerPolyline(QObject *parent = 0);
    ~DrawerPolyline();

    
    
    void addPoint(double point[3]);

    
    
    
    
    
    void setPoint(int i, double point[3]);

    
    
    
    void removePoint(int i);

    
    vtkProp* getAsVtkProp();

    
    int getNumberOfPoints();

    
    double* getPoint(int position);

    
    void deleteAllPoints();

    
    double getDistanceToPoint(double *point3D, double closestPoint[3]);

    void getBounds(double bounds[6]);

    
    QList<QVector<double> > getPointsList();

public slots:
    void update();

protected slots:
    void updateVtkProp();

private:
    
    void buildVtkPoints();

    
    void updateVtkActorProperties();

private:
    
    QList<QVector<double> > m_pointsList;

    
    vtkPolyData *m_vtkPolydata;
    vtkPoints *m_vtkPoints;
    vtkCellArray *m_vtkCellArray;
    vtkActor2D *m_vtkActor;
    vtkActor2D *m_vtkBackgroundActor;
    StipplingVtkOpenGLPolyDataMapper2D *m_vtkMapper;

    
    vtkPropAssembly *m_vtkPropAssembly;
};

}

#endif
