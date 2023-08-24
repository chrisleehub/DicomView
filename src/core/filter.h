#ifndef FILTER_H
#define FILTER_H

#include "filteroutput.h"

class vtkAlgorithm;

namespace dview {

 
                                                                                   
                                                                                                   
  
class Filter {

    
    friend class FilterOutput;

public:
    virtual ~Filter();

    
    virtual void update();

    
    FilterOutput getOutput();

private:
    
    
    virtual vtkAlgorithm* getVtkAlgorithm() const = 0;

};

}

#endif
