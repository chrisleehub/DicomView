#ifndef VTKIMAGEDATACREATOR_H
#define VTKIMAGEDATACREATOR_H

#include <array>

#include <vtkSmartPointer.h>

class vtkImageData;

namespace dview {

 
                                                                                                           
  
class VtkImageDataCreator {

public:

    VtkImageDataCreator();

    
    VtkImageDataCreator& setOrigin(double origin[3]);
    
    VtkImageDataCreator& setSpacing(double spacing[3]);
    
    VtkImageDataCreator& setDimensions(std::array<int, 3> dimensions);
    
    VtkImageDataCreator& setNumberOfComponents(int numberOfComponents);

    
    template <class T>
    vtkSmartPointer<vtkImageData> create(const T *data);
    
    
    template <class T> vtkSmartPointer<vtkImageData> createVtkImageData(int width, int height, int depth, const T *data);

private:

    double m_origin[3];
    double m_spacing[3];
    std::array<int, 3> m_dimensions;
    int m_numberOfComponents;

};

} 

#endif 
