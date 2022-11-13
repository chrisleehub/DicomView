#ifndef DVIEWROTATE3DTOOL_H
#define DVIEWROTATE3DTOOL_H

#include "tool.h"

class vtkInteractorStyle;

namespace dview {

class QViewer;

 
                                                             
   
class Rotate3DTool : public Tool {
Q_OBJECT
public:
    enum { None, Rotating, Spinning };

    explicit Rotate3DTool(QViewer *viewer, QObject *parent = nullptr);
    ~Rotate3DTool() override;

    void handleEvent(unsigned long eventID) override;

private slots:
    
    void startRotate3D();

    
    void doRotate3D();

    
    void endRotate3D();

private:
    
    vtkInteractorStyle *m_interactorStyle;

    
    int m_state;
};

}

#endif
