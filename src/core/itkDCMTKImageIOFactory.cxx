                                                                         
  
                                         
  
                                                                   
                                                                    
                                           
  
                                                         
  
                                                                       
                                                                     
                                                                            
                                                                       
                                  
  
                                                                            
#include "itkDCMTKImageIOFactory.h"
#include "itkDCMTKImageIO.h"
#include "itkVersion.h"

namespace itk
{
DCMTKImageIOFactory::DCMTKImageIOFactory()
{
  this->RegisterOverride( "itkImageIOBase",
                          "itkDCMTKImageIO",
                          "DICOM Image IO",
                          1,
                          CreateObjectFunction< DCMTKImageIO >::New() );
}

DCMTKImageIOFactory::~DCMTKImageIOFactory()
{}

const char *
DCMTKImageIOFactory::GetITKSourceVersion(void) const
{
  return ITK_SOURCE_VERSION;
}

const char *
DCMTKImageIOFactory::GetDescription() const
{
  return "DCMTK ImageIO Factory, allows the loading of DICOM images into Insight";
}




static bool DCMTKImageIOFactoryHasBeenRegistered;

void DCMTKImageIOFactoryRegister__Private(void)
{
  if( ! DCMTKImageIOFactoryHasBeenRegistered )
    {
    DCMTKImageIOFactoryHasBeenRegistered = true;
    DCMTKImageIOFactory::RegisterOneFactory();
    }
}

} 
