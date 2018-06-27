#ifndef VTKIMAGEMAPTOWINDOWLEVELCOLORS3_H
#define VTKIMAGEMAPTOWINDOWLEVELCOLORS3_H

#include "vtkImageMapToColors.h"

class VTK_EXPORT vtkImageMapToWindowLevelColors3 : public vtkImageMapToColors
{
public:
  static vtkImageMapToWindowLevelColors3 *New();
  vtkTypeMacro(vtkImageMapToWindowLevelColors3,vtkImageMapToColors)
  void PrintSelf(ostream& os, vtkIndent indent);

  
  
  
  
  vtkSetMacro( Window, double );
  vtkGetMacro( Window, double );

  
  
  
  
  vtkSetMacro( Level, double );
  vtkGetMacro( Level, double );

protected:
  vtkImageMapToWindowLevelColors3();
  ~vtkImageMapToWindowLevelColors3();

  virtual int RequestInformation (vtkInformation *, vtkInformationVector **, vtkInformationVector *);
  void ThreadedRequestData(vtkInformation *request,
                           vtkInformationVector **inputVector,
                           vtkInformationVector *outputVector,
                           vtkImageData ***inData, vtkImageData **outData,
                           int extent[6], int id);
  virtual int RequestData(vtkInformation *request,
                          vtkInformationVector **inputVector,
                          vtkInformationVector *outputVector);

  double Window;
  double Level;

private:
  vtkImageMapToWindowLevelColors3(const vtkImageMapToWindowLevelColors3&);  
  void operator=(const vtkImageMapToWindowLevelColors3&);  
};

#endif
