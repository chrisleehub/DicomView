#ifndef DVIEW_PHASEFILTER_H
#define DVIEW_PHASEFILTER_H

#include "filter.h"

namespace dview {

class VtkImageExtractPhase;

 
                                                                                              
  
class PhaseFilter : public Filter
{
public:
    PhaseFilter();
    virtual ~PhaseFilter();

    
    void setInput(vtkImageData *input);
    
    void setInput(FilterOutput input);

    
    int getNumberOfPhases() const;
    
    void setNumberOfPhases(int numberOfPhases);

    
    int getPhase() const;
    
    void setPhase(int phase);

private:
    
    virtual vtkAlgorithm* getVtkAlgorithm() const override;

private:
    
    VtkImageExtractPhase *m_filter;

};

} 

#endif 
