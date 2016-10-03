#ifndef DVIEWSLICELOCATOR_H
#define DVIEWSLICELOCATOR_H

#include "orthogonalplane.h"

namespace dview {

class Volume;
class ImagePlane;

 
                                                                    
  
class SliceLocator {
public:
    SliceLocator();
    ~SliceLocator();

    
    void setVolume(Volume *volume);

    
    void setPlane(const OrthogonalPlane &plane);
    
    
    
    
    int getNearestSlice(const double point[3]);
    int getNearestSlice(ImagePlane *imagePlane);

private:
    
    
    bool isWithinProximityBounds(double distanceToSlice);

private:
    
    static const double SliceProximityFactor;
    
    
    Volume *m_volume;
    
    
    OrthogonalPlane m_volumePlane;
};

} 

#endif
