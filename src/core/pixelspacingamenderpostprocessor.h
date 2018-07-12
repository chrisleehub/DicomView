#ifndef DVIEWPIXELSPACINGAMENDERPOSTPROCESSOR_H
#define DVIEWPIXELSPACINGAMENDERPOSTPROCESSOR_H

#include "postprocessor.h"

namespace dview {

 
                                                                                                         
  
class PixelSpacingAmenderPostProcessor : public Postprocessor {
public:
    
    virtual void postprocess(Volume *volume);
};

} 

#endif 
