#ifndef DVIEWQ3DORIENTATIONMARKER_H
#define DVIEWQ3DORIENTATIONMARKER_H

#include <QObject>

class vtkOrientationMarkerWidget;
class vtkRenderWindowInteractor;
class vtkAnnotatedCubeActor;

namespace dview {

 
                                                                                                                                   
                                                                                                                                                       
   
class Q3DOrientationMarker : public QObject {
Q_OBJECT
public:
    Q3DOrientationMarker(vtkRenderWindowInteractor *interactor, QObject *parent = 0);

    ~Q3DOrientationMarker();

    
    void setOrientationText(QString right, QString left, QString posterior, QString anterior, QString superior, QString inferior);

public slots:
    
    void setEnabled(bool enable);
    void enable();
    void disable();

private:
    
    vtkOrientationMarkerWidget *m_markerWidget;

    
    vtkAnnotatedCubeActor *m_cubeActor;
};

}

#endif
