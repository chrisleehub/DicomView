#ifndef DVIEWDRAWERPOLYGON_H
#define DVIEWDRAWERPOLYGON_H

#include "drawerprimitive.h"
#include "q2dviewer.h"
#include "line3d.h"

class vtkPolyData;
class vtkPoints;
class vtkCellArray;
class vtkActor2D;
class vtkPolyDataMapper2D;
class vtkPropAssembly;

namespace dview {

 
                                      
   
class DrawerPolygon : public DrawerPrimitive {
Q_OBJECT
public:
    DrawerPolygon(QObject *parent = 0);
    ~DrawerPolygon();

    
    
    void addVertix(double point[3]);
    void addVertix(double x, double y, double z);

    
    void removeVertices();

    
    
    
    
    
    void setVertix(int i, double point[3]);
    void setVertix(int i, double x, double y, double z);

    
    const double* getVertix(int i) const;

    
    QList<Line3D> getSegments();
    
    vtkProp* getAsVtkProp();

    
    int getNumberOfPoints() const;

    
    double getDistanceToPoint(double *point3D, double closestPoint[3]);

    void getBounds(double [6]);

    
    
    void get2DPlaneIndices(int &x, int &y) const;

    
    vtkPolyData* getVtkPolyData() const;

public slots:
    void update();

protected slots:
    void updateVtkProp();

private:

    
    void buildVtkPipeline();
    
    void buildVtkPoints();
    
    void updateVtkActorProperties();

private:
    
    QList<QVector<double> > m_pointsList;
    
    bool m_pointsChanged;

    
    vtkPolyData *m_vtkPolyData;
    vtkPoints *m_vtkPoints;
    vtkCellArray *m_vtkCellArray;
    vtkActor2D *m_vtkActor;
    vtkActor2D *m_vtkBackgroundActor;
    vtkPolyDataMapper2D *m_vtkMapper;

    
    vtkPropAssembly *m_vtkPropAssembly;
};

}

#endif
