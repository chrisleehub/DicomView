#ifndef __itkDCMTKImageIO_h
#define __itkDCMTKImageIO_h


#include <fstream>
#include <stdio.h>
#include "itkImageIOBase.h"
#include "dcmtk/dcmimgle/dcmimage.h"

namespace itk
{
                     
  
                                        
  
                      
  
                      
  
class ITK_EXPORT DCMTKImageIO:public ImageIOBase
{
public:
                              
  typedef DCMTKImageIO              Self;
  typedef ImageIOBase               Superclass;
  typedef SmartPointer< Self >      Pointer;

                                                     
  itkNewMacro(Self);

                                                      
  itkTypeMacro(DCMTKImageIO, Superclass);

     
  void SetDicomImagePointer( DicomImage* UserProvided)
    {
    m_DImage = UserProvided;
    m_DicomImageSetByUser = true;
    };

                                                                       

                                                                      
                      
  virtual bool CanReadFile(const char *);

                                                                     
  virtual void ReadImageInformation();

                                                               
  virtual void Read(void *buffer);

                                                                       

                                                                       
                      
  virtual bool CanWriteFile(const char *);

                                                                     
  virtual void WriteImageInformation();

                                                                      
                                                
  virtual void Write(const void *buffer);

                                                                                                
  bool GetReadFrameByFrame() const;
  void SetReadFrameByFrame(bool readFrameByFrame);

  DCMTKImageIO();
  ~DCMTKImageIO();
  void PrintSelf(std::ostream & os, Indent indent) const;

private:
  DCMTKImageIO(const Self &);     
  void operator=(const Self &); 

  void OpenDicomImage();

                                                                      
  bool m_UseJPEGCodec;
  bool m_UseJPLSCodec;
  bool m_UseRLECodec;

  DicomImage* m_DImage;

  bool m_DicomImageSetByUser;

  double      m_RescaleSlope;
  double      m_RescaleIntercept;
  std::string m_LastFileName;

  bool m_ReadFrameByFrame;
};
} 

#endif 
