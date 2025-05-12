// note: reviewed
﻿#ifndef DVIEWDISTANCEMEASURECOMPUTER_H
#define DVIEWDISTANCEMEASURECOMPUTER_H

#include "measurecomputer.h"

namespace dview {

class DrawerLine;

 
                                          
  
class DistanceMeasureComputer : public MeasureComputer {
public:
    DistanceMeasureComputer(DrawerLine *line);
    ~DistanceMeasureComputer();

    double computeMeasure(Image *image, double dataSpacing[3]);

    double computeMeasureExplicit(double dataSpacing[3], const PixelSpacing2D &desiredSpacing);

    int getMeasureDimensions();

private:
    DrawerLine *m_line;
};

} 

#endif
