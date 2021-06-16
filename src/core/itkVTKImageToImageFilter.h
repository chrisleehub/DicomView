                                                                         

                                                        
                                                     
                
                                         
                             

                                                             
                                                                            

                                                                    
                                                                        
                                                                    

                                                                          
#ifndef __itkVTKImageToImageFilter_h
#define __itkVTKImageToImageFilter_h

#include "itkVTKImageImport.h"
#include "vtkImageExport.h"
#include "vtkImageData.h"

#ifndef vtkFloatingPointType
#define vtkFloatingPointType float
#endif

namespace itk
{

                              
                                                            
                                             
  
                                                                           
                                                                         
                                                                        
                                                                       
           
  
                          
  
template <class TOutputImage >
class ITK_EXPORT VTKImageToImageFilter : public ProcessObject
{
public:
                              
  typedef VTKImageToImageFilter       Self;
  typedef ProcessObject             Superclass;
  typedef SmartPointer<Self>        Pointer;
  typedef SmartPointer<const Self>  ConstPointer;

                                                     
  itkNewMacro(Self);

                                                      
  itkTypeMacro(VTKImageToImageFilter, ProcessObject);

                    
  typedef TOutputImage OutputImageType;
  typedef typename    OutputImageType::ConstPointer    OutputImagePointer;
  typedef VTKImageImport< OutputImageType >   ImporterFilterType;
  typedef typename ImporterFilterType::Pointer         ImporterFilterPointer;

                                             
                                                                       
  const OutputImageType *  GetOutput() const;

                                                 
  void SetInput( vtkImageData * );

                                                  
                                                     
                                  
  vtkImageExport * GetExporter() const;

                                                  
                                                     
                                  
  ImporterFilterType * GetImporter() const;

                                                   
  void Update();

protected:
  VTKImageToImageFilter();
  virtual ~VTKImageToImageFilter();

private:
  VTKImageToImageFilter(const Self&); 
  void operator=(const Self&); 

  ImporterFilterPointer       m_Importer;
  vtkImageExport            * m_Exporter;

};

} 

#ifndef ITK_MANUAL_INSTANTIATION
#include "itkVTKImageToImageFilter.txx"
#endif

#endif
