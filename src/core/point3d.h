#ifndef DVIEWPOINT3D_H
#define DVIEWPOINT3D_H

class QString;

namespace dview {

 
                                                    
  
class Point3D {
public:
    Point3D();
    Point3D(double point[3]);
    Point3D(double x, double y, double z);
    ~Point3D();

    
    void set(int i, double value);

    
    double at(int i) const;

    
    double& operator[](int index);
    const double& operator[](int index) const;

    
    bool operator==(const Point3D &point);

    
    const QString getAsQString() const;
    
    
    double* getAsDoubleArray();

private:
    
    double m_point[3];
};

} 

#endif
