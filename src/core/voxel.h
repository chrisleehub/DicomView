#ifndef DVIEWVOXEL_H
#define DVIEWVOXEL_H

#include <QVector>

namespace dview {

 
                                                
                                                                                                               
                                                                                                                                  
  
class Voxel {
public:
    Voxel();
    ~Voxel();

    
    void addComponent(double x);

    
    double getComponent(int i) const;
    
    
    int getNumberOfComponents() const;
    
    
    bool isEmpty() const;
    
    
    void reset();
    
    
    QString getAsQString() const;

    
    bool operator==(const Voxel &voxel) const;

    
    
    Voxel operator+(const Voxel &value) const;

    
    
    Voxel& operator+=(const Voxel &voxel);
    
    
    
    Voxel operator-(const Voxel &value) const;

    
    
    Voxel& operator-=(const Voxel &voxel);
    
    
    
    
    Voxel operator*(const Voxel &value) const;
    
    
    Voxel operator/(double value) const;

private:
    
    QVector<double> m_values;
};

} 

#endif
