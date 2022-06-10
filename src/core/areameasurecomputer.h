#ifndef DVIEWAREAMEASURECOMPUTER_H
#define DVIEWAREAMEASURECOMPUTER_H

#include "measurecomputer.h"

namespace dview {

class DrawerPolygon;

 
                                         
  
class AreaMeasureComputer : public MeasureComputer {
public:
    AreaMeasureComputer(DrawerPolygon *polygon);
    ~AreaMeasureComputer();

    double computeMeasure(Image *image, double dataSpacing[3]);

    double computeMeasureExplicit(double dataSpacing[3], const PixelSpacing2D &desiredSpacing);
    
    int getMeasureDimensions();

private:
    DrawerPolygon *m_polygon;
};

} 

#endif
