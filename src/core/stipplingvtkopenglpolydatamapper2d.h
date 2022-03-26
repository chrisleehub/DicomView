#ifndef DVIEW_STIPPLINGVTKOPENGLPOLYDATAMAPPER2D_H
#define DVIEW_STIPPLINGVTKOPENGLPOLYDATAMAPPER2D_H

#include <vtkOpenGLPolyDataMapper2D.h>

namespace dview {

 
                                                                                                                                               
  
class StipplingVtkOpenGLPolyDataMapper2D : public vtkOpenGLPolyDataMapper2D
{
public:
    vtkTypeMacro(StipplingVtkOpenGLPolyDataMapper2D, vtkOpenGLPolyDataMapper2D)
    static StipplingVtkOpenGLPolyDataMapper2D *New();

    void PrintSelf(std::ostream &os, vtkIndent indent) override;

protected:
    StipplingVtkOpenGLPolyDataMapper2D() = default;
    ~StipplingVtkOpenGLPolyDataMapper2D() override = default;

    
    void BuildShaders(std::string &vertexCode, std::string &fragmentCode, std::string &geometryCode, vtkViewport *renderer, vtkActor2D *actor) override;
    
    void SetMapperShaderParameters(vtkOpenGLHelper &cellBO, vtkViewport *renderer, vtkActor2D *actor) override;

private:
    StipplingVtkOpenGLPolyDataMapper2D(const StipplingVtkOpenGLPolyDataMapper2D&) = delete;
    void operator=(const StipplingVtkOpenGLPolyDataMapper2D&) = delete;

};

} 

#endif 
