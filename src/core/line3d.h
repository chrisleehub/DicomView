#ifndef DVIEWLINE3D_H
#define DVIEWLINE3D_H

#include "point3d.h"

#include <QPair>

namespace dview {

 
                                                   
  
class Line3D {
public:
    Line3D();
    Line3D(const Point3D &firstPoint, const Point3D &secondPoint);
    ~Line3D();

    
    void setFirstPoint(const Point3D &point);
    void setSecondPoint(const Point3D &point);

    
    Point3D getFirstPoint() const;
    Point3D getSecondPoint() const;
    
    Point3D getPoint(int i) const;

private:
    
    QPair<Point3D, Point3D> m_linePoints;
};

} 

#endif
