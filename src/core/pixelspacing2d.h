#ifndef DVIEWPIXELSPACING2D_H
#define DVIEWPIXELSPACING2D_H

namespace dview {

 
                                 
  
class PixelSpacing2D {
public:
    PixelSpacing2D();
    PixelSpacing2D(double x, double y);
    ~PixelSpacing2D();
    
    
    void setX(double x);
    void setY(double y);

    
    double x() const;
    double y() const;

    
    
    bool isValid() const;

    
    
    
    bool isEqual(const PixelSpacing2D &spacing, int decimalPrecision = 3) const;

private:
    
    double m_x;
    double m_y;
};

} 

#endif 
