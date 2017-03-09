                                                                         

                                                        
                                                     
                
                                         
                             

                                                             
                                                                            

                                                                    
                                                                        
                                                                    

                                                                          
#ifndef __itkImageToVTKImageFilter_h
#define __itkImageToVTKImageFilter_h

#include "itkVTKImageExport.h"
#include <vtkImageImport.h>
#include "vtkImageData.h"

namespace itk
{

                              
                                                            
                                            
  
                                                                           
                                                                         
                                                                        
                                                                       
           
  
                          
  
template <class TInputImage >
class ITK_EXPORT ImageToVTKImageFilter : public ProcessObject
{
public:
                              
  typedef ImageToVTKImageFilter       Self;
  typedef ProcessObject             Superclass;
  typedef SmartPointer<Self>        Pointer;
  typedef SmartPointer<const Self>  ConstPointer;

                                                     
  itkNewMacro(Self);

                                                      
  itkTypeMacro(ImageToVTKImageFilter, ProcessObject);

                    
  typedef TInputImage InputImageType;
  typedef typename    InputImageType::ConstPointer    InputImagePointer;
  typedef VTKImageExport< InputImageType>            ExporterFilterType;
  typedef typename ExporterFilterType::Pointer        ExporterFilterPointer;

                                             
                                                                       
  vtkImageData *  GetOutput() const;

                                                
  void SetInput( const InputImageType * );

                                                  
                                                     
                                  
  vtkImageImport * GetImporter() const;

                                                  
                                                     
                                  
  ExporterFilterType * GetExporter() const;

                                                   
  void Update();

protected:
  ImageToVTKImageFilter();
  virtual ~ImageToVTKImageFilter();

private:
  ImageToVTKImageFilter(const Self&); 
  void operator=(const Self&); 

  ExporterFilterPointer       m_Exporter;
  vtkImageImport            * m_Importer;

};

} 

#ifndef ITK_MANUAL_INSTANTIATION
#include "itkImageToVTKImageFilter.txx"
#endif

#endif
