#ifndef DVIEWDRAWERBITMAP_H
#define DVIEWDRAWERBITMAP_H

#include "drawerprimitive.h"

#include <vtkSmartPointer.h>

class QColor;
class vtkImageActor;

namespace dview {

 
                                                                                                          
                                                                                                                                
    
                                                                                                                         
                                                                                                                

                                                                                                          
  
class DrawerBitmap : public DrawerPrimitive {
Q_OBJECT
public:
    DrawerBitmap(QObject *parent = 0);
    ~DrawerBitmap();

    
    void setOrigin(double origin[3]);
    
    
    void setSpacing(double spacing[3]);

    
    void setData(unsigned int width, unsigned int height, unsigned char *data);
    
    
    void setBackgroundOpacity(double opacity);

    
    void setBackgroundColor(const QColor &color);

    
    void setForegroundColor(const QColor &color);

    vtkProp* getAsVtkProp();

    double getDistanceToPoint(double *point3D, double closestPoint[3]);

    void getBounds(double bounds[6]);

public slots:
    void update();

protected slots:
    void updateVtkProp();

private:
    
    double m_origin[3];

    
    double m_spacing[3];

    
    unsigned int m_width, m_height;
    
    
    unsigned char *m_data;
    
    
    double m_backgroundOpacity;

    
    QColor m_backgroundColor;

    
    QColor m_foregroundColor;

    
    vtkSmartPointer<vtkImageActor> m_imageActor;
};

} 

#endif 
