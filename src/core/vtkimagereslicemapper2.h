#ifndef DVIEW_VTKIMAGERESLICEMAPPER2_H
#define DVIEW_VTKIMAGERESLICEMAPPER2_H

#include <vtkImageResliceMapper.h>

namespace dview {

 
                                                                                                                                      
  
class VtkImageResliceMapper2 : public vtkImageResliceMapper
{
public:
    static VtkImageResliceMapper2* New();

    vtkTypeMacro(VtkImageResliceMapper2, vtkImageResliceMapper)

    
    vtkImageData* getResliceOutput();

    
    vtkMatrix4x4* getSliceToWorldMatrix() const;

    using Superclass::Update;

protected:
    VtkImageResliceMapper2();
    virtual ~VtkImageResliceMapper2();

};

} 

#endif 
