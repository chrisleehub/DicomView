#ifndef DVIEW_VTKIMAGEEXTRACTPHASE_H
#define DVIEW_VTKIMAGEEXTRACTPHASE_H

#include <vtkThreadedImageAlgorithm.h>

namespace dview {

 
                                                                                                              
  
                                                             
  
class VtkImageExtractPhase : public vtkThreadedImageAlgorithm
{
public:
    static VtkImageExtractPhase* New();

    vtkTypeMacro(VtkImageExtractPhase, vtkThreadedImageAlgorithm)

    virtual void PrintSelf(std::ostream &os, vtkIndent indent) override;

    
    int getNumberOfPhases() const;
    
    void setNumberOfPhases(int numberOfPhases);

    
    int getPhase() const;
    
    void setPhase(int phase);

protected:
    VtkImageExtractPhase();
    virtual ~VtkImageExtractPhase();

    
    virtual int RequestInformation(vtkInformation *request, vtkInformationVector **inputVector, vtkInformationVector *outputVector) override;

    
    virtual int RequestUpdateExtent(vtkInformation *request, vtkInformationVector **inputVector, vtkInformationVector *outputVector) override;

    
    virtual void ThreadedRequestData(vtkInformation *request, vtkInformationVector **inputVector, vtkInformationVector *outputVector, vtkImageData ***inData,
                                     vtkImageData **outData, int outExtent[6], int threadId) override;

private:
    
    bool canExtractPhase(vtkInformation *inInfo) const;

    
    void computeInputExtentFromOutputExtent(int inExtent[6], const int outExtent[6]) const;

private:
    
    int m_numberOfPhases;
    
    int m_phase;

};

} 

#endif 
