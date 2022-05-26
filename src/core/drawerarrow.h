#ifndef DVIEW_DRAWERARROW_H
#define DVIEW_DRAWERARROW_H

#include "drawerprimitive.h"

#include "vector3.h"

#include <vtkNew.h>

class vtkActor2D;
class vtkLineSource;
class vtkPolyDataMapper2D;
class vtkPropAssembly;

namespace dview {

 
                                                                          
  
class DrawerArrow : public DrawerPrimitive
{
    Q_OBJECT

public:
    explicit DrawerArrow(QObject *parent = nullptr);
    ~DrawerArrow() override;

    
    const Vector3& getStartPoint() const;
    
    void setStartPoint(const Vector3 &point);

    
    const Vector3& getEndPoint() const;
    
    void setEndPoint(const Vector3 &point);

    
    void setScale(double scale);
    
    void setViewPlaneNormal(const Vector3 &normal);

    vtkProp* getAsVtkProp() override;
    double getDistanceToPoint(double *point3D, double closestPoint[3]) override;
    void getBounds(double bounds[6]) override;

public slots:
    void update() override;

protected slots:
    void updateVtkProp() override;

private:
    void updateVtkActorProperties();

private:
    
    Vector3 m_startPoint;
    
    Vector3 m_endPoint;

    
    double m_scale;
    
    Vector3 m_viewPlaneNormal;

    vtkNew<vtkLineSource> m_lineSource;
    vtkNew<vtkLineSource> m_tipTopSource;
    vtkNew<vtkLineSource> m_tipBottomSource;

    vtkNew<vtkPolyDataMapper2D> m_lineMapper;
    vtkNew<vtkPolyDataMapper2D> m_tipTopMapper;
    vtkNew<vtkPolyDataMapper2D> m_tipBottomMapper;

    vtkNew<vtkActor2D> m_lineActor;
    vtkNew<vtkActor2D> m_tipTopActor;
    vtkNew<vtkActor2D> m_tipBottomActor;
    vtkNew<vtkActor2D> m_backgroundLineActor;
    vtkNew<vtkActor2D> m_backgroundTipTopActor;
    vtkNew<vtkActor2D> m_backgroundTipBottomActor;

    vtkNew<vtkPropAssembly> m_propAssembly;
};

} 

#endif 
