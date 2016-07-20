#ifndef FILTEROUTPUT_H
#define FILTEROUTPUT_H

class vtkAlgorithmOutput;
class vtkImageData;

namespace dview {

class Filter;

 
                                                        
                                                                                            
  
class FilterOutput {

public:
    
    explicit FilterOutput(Filter *filter);

    
    Filter* getFilter() const;

    
    vtkAlgorithmOutput* getVtkAlgorithmOutput();

    
    vtkImageData* getVtkImageData();

private:
    
    Filter *m_filter;

};

}

#endif
