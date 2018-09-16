#ifndef ORTHOGONALPLANE_H
#define ORTHOGONALPLANE_H

namespace dview {

 
                                           
  
class OrthogonalPlane {

public:
    
    enum Plane { XYPlane = 2, YZPlane = 0, XZPlane = 1 };

    OrthogonalPlane(Plane plane = XYPlane);

    
    void getXYZIndexes(int &x, int &y, int &z) const;
    int getXIndex() const;
    int getYIndex() const;
    int getZIndex() const;

    
    operator Plane() const;

private:
    Plane m_plane;

};

}

#endif 
