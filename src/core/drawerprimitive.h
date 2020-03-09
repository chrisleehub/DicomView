#ifndef DVIEWDRAWERPIMITIVE_H
#define DVIEWDRAWERPIMITIVE_H

#include <QObject>
#include <QColor>

class vtkProp;
class vtkCoordinate;

namespace dview {

 
                                                              

                                                                        
                                                                         
   
class DrawerPrimitive : public QObject {
Q_OBJECT
public:
    DrawerPrimitive(QObject *parent = 0);
    ~DrawerPrimitive();

    
    virtual void setVisibility(bool visible);
    void visibilityOn();
    void visibilityOff();
    bool isVisible() const;

    enum { WorldCoordinateSystem, DisplayCoordinateSystem };

    
    
    void setCoordinateSystem(int system);
    int getCoordinateSystem() const;

    
    void setColor(QColor color);
    QColor getColor() const;

    
    
    void setFilled(bool fill);
    bool isFilled() const;

    enum LinePatternType{ ContinuousLinePattern = 0xFFFF, DiscontinuousLinePattern = 0xFF00 };

    
    void setLinePattern(int pattern);
    int getLinePattern() const;

    
    void setLineWidth(double width);
    double getLineWidth() const;

    
    void setOpacity(double opacity);
    double getOpacity() const;

    
    void setErasable(bool erasable);
    bool isErasable() const;

    
    
    
    
    
    virtual vtkProp* getAsVtkProp();

    
    
    
    
    bool isModified() const;

    
    
    virtual double getDistanceToPoint(double *point3D, double closestPoint[3]) = 0;

    
    
    virtual void getBounds(double bounds[6]) = 0;

    
    
    
    
    
    
    
    
    
    
    

    
    
    void increaseReferenceCount();

    
    
    void decreaseReferenceCount();

    
    
    int getReferenceCount() const;

    
    
    bool hasOwners() const;

public slots:
    
    
    
    
    virtual void update() = 0;

signals:
    
    void changed();

    
    void dying(DrawerPrimitive *);

protected slots:
    
    
    virtual void updateVtkProp(){};

    
    
    void setModified(bool modified = true);

public:
    
    
    
    
    vtkCoordinate* getVtkCoordinateObject();

protected:
    
    enum RepresentationType { VTKRepresentation, OpenGLRepresentation };

    
    RepresentationType m_internalRepresentation;

    
    bool m_isVisible;

    
    int m_coordinateSystem;

    
    QColor m_color;

    
    bool m_isFilled;

    
    int m_linePattern;

    
    double m_lineWidth;

    
    double m_opacity;

    
    bool m_modified;

private:
    
    bool m_isErasable;
    
    
    int m_referenceCount;

    
    vtkCoordinate *m_coordinate;

};

}

#endif
