#include "vtkimagereslicemapper2.h"

#include <vtkImageResliceToColors.h>
#include <vtkObjectFactory.h>

namespace dview {

vtkStandardNewMacro(VtkImageResliceMapper2)

vtkImageData* VtkImageResliceMapper2::getResliceOutput()
{
    this->ImageReslice->UpdateWholeExtent();
    return this->ImageReslice->GetOutput();
}

vtkMatrix4x4* VtkImageResliceMapper2::getSliceToWorldMatrix() const
{
    return this->SliceToWorldMatrix;
}

VtkImageResliceMapper2::VtkImageResliceMapper2()
{
}

VtkImageResliceMapper2::~VtkImageResliceMapper2()
{
}

} 
