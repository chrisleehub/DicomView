#ifndef POSTPROCESSOR_H
#define POSTPROCESSOR_H

namespace dview {

class Volume;

 
                                                                                             
  
class Postprocessor {

public:
    virtual ~Postprocessor();

    
    virtual void postprocess(Volume *volume) = 0;

};

} 

#endif 
