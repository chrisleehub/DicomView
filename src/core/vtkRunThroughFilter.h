#ifndef __vtkRunThroughFilter_h
#define __vtkRunThroughFilter_h

#include "vtkDataSetAlgorithm.h"

class vtkFieldData;

class  vtkRunThroughFilter : public vtkDataSetAlgorithm
{
public:
  vtkTypeMacro(vtkRunThroughFilter,vtkDataSetAlgorithm);
  void PrintSelf(ostream& os, vtkIndent indent);

  
  
  static vtkRunThroughFilter *New();


protected:

  vtkRunThroughFilter() {};
  virtual ~vtkRunThroughFilter() {};

  int RequestData(vtkInformation *, vtkInformationVector **, vtkInformationVector *);

private:
  vtkRunThroughFilter(const vtkRunThroughFilter&);  
  void operator=(const vtkRunThroughFilter&);  
};

#endif
