#ifndef DVIEWVOXELSHADER_H
#define DVIEWVOXELSHADER_H

#include "hdrcolor.h"
#include "vector3.h"

namespace dview {

class TrilinearInterpolator;

 
                                                                                                                                         
   
class VoxelShader {

public:
    VoxelShader();
    virtual ~VoxelShader();

    
    virtual HdrColor shade(const Vector3 &position, int offset, const Vector3 &direction, float remainingOpacity, const HdrColor &baseColor = HdrColor()) = 0;
    
    virtual HdrColor shade(const Vector3 &position, const Vector3 &direction, const TrilinearInterpolator *interpolator, float remainingOpacity,
                            const HdrColor &baseColor = HdrColor()) = 0;
    
    virtual QString toString() const;

};

}

#endif
