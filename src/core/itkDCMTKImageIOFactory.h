                                                                                    
                                                                            
                                       
                                   
                           

                                                                                     
                                                                               
                                                                                     
                                                                                     
                                                                             
                                      

                                                                    
                    

                                         

                                                                   
                                                                    
                                           

                                                         

                                                                       
                                                                     
                                                                            
                                                                       
                                  
                                                                                      

#ifndef __itkDCMTKImageIOFactory_h
#define __itkDCMTKImageIOFactory_h

#include "itkObjectFactoryBase.h"
#include "itkImageIOBase.h"

namespace itk
{
                            
                                                                           
                      
  
class ITK_EXPORT DCMTKImageIOFactory:public ObjectFactoryBase
{
public:
                              
  typedef DCMTKImageIOFactory        Self;
  typedef ObjectFactoryBase          Superclass;
  typedef SmartPointer< Self >       Pointer;
  typedef SmartPointer< const Self > ConstPointer;

                                                                    
  virtual const char * GetITKSourceVersion(void) const;

  virtual const char * GetDescription(void) const;

                                     
  itkFactorylessNewMacro(Self);

                                                      
  itkTypeMacro(BMPImageIOFactory, ObjectFactoryBase);

                                        
  static void RegisterOneFactory(void)
  {
    DCMTKImageIOFactory::Pointer DCMTKFactory = DCMTKImageIOFactory::New();

    ObjectFactoryBase::RegisterFactory(DCMTKFactory);
  }

protected:
  DCMTKImageIOFactory();
  ~DCMTKImageIOFactory();
private:
  DCMTKImageIOFactory(const Self &); 
  void operator=(const Self &);    
};
} 

#endif
