#ifndef IMAGEPIPELINE_H
#define IMAGEPIPELINE_H

#include "filter.h"

class vtkImageData;
class vtkRunThroughFilter;

namespace dview {

class PhaseFilter;
class TransferFunction;
class VoiLut;
class WindowLevelFilter;

 
                                                                                                                                            
  
class ImagePipeline : public Filter {

public:
    ImagePipeline();
    virtual ~ImagePipeline();

    
    void setInput(vtkImageData *input);
    
    void setInput(FilterOutput input);

    
    void setNumberOfPhases(int numberOfPhases);
    
    void setPhase(int phase);
    
    vtkImageData* getPhaseOutput();

    
    void enableColorMapping(bool enable);
    
    void setVoiLut(const VoiLut &voiLut);
    
    void setTransferFunction(const TransferFunction &transferFunction);
    
    void clearTransferFunction();

private:
    
    virtual vtkAlgorithm* getVtkAlgorithm() const;

    
    void rebuild();

private:
    
    PhaseFilter *m_phaseFilter;
    
    WindowLevelFilter *m_windowLevelLUTFilter;
    
    vtkRunThroughFilter *m_outputFilter;

    
    vtkImageData *m_input;

    
    bool m_enableColorMapping;
    
    bool m_hasTransferFunction;

};

}
#endif 
