#ifndef DVIEWMAGNIFYINGGLASSTOOL_H
#define DVIEWMAGNIFYINGGLASSTOOL_H

#include "tool.h"

#include <vtkSmartPointer.h>

class vtkRenderer;
class vtkCamera;
class QPoint;
class QSize;

namespace dview {

class Q2DViewer;

 
                                                                                        
                                                                                                        
  
class MagnifyingGlassTool : public Tool {
Q_OBJECT
public:
    explicit MagnifyingGlassTool(QViewer *viewer, QObject *parent = nullptr);
    ~MagnifyingGlassTool() override;

    void handleEvent(unsigned long eventID) override;

protected:
    
    Q2DViewer *m_2DViewer;

private slots:
    
    void update();

    
    void updateMagnifiedView();
    
    
    void updateCamera();

    
    void removeMagnifiedRenderer();

private:
    
    void enableConnections(bool enable = true);

    
    void addMagnifiedRenderer();

    
    void updateMagnifiedRendererViewport(const QPoint &center, const QSize &viewerSize);

    
    double getZoomFactor();

    
    
    void setFocalPoint(const double cursorPosition[3]);
private:
    
    vtkRenderer *m_magnifiedRenderer;
    
    
    bool m_magnifyingRendererIsVisible;
    
    
    vtkSmartPointer<vtkCamera> m_magnifiedCamera;
};

}

#endif
