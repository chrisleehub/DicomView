#ifndef DVIEWDISPLAYSHUTTER_H
#define DVIEWDISPLAYSHUTTER_H

#include <QPolygon>

#include "vtkSmartPointer.h"

class QColor;
class QImage;

class vtkImageData;

namespace dview {


                                                                                       
                                                                                                                                 
                                     
  
class DisplayShutter {
public:
    DisplayShutter();
    ~DisplayShutter();

    enum ShapeType { UndefinedShape = 0, RectangularShape, PolygonalShape, CircularShape };
    
    
    void setShape(ShapeType shape);
    ShapeType getShape() const;

    
    QString getShapeAsDICOMString() const;
    
    
    void setShutterValue(unsigned short int value);
    unsigned short int getShutterValue() const;

    
    QColor getShutterValueAsQColor() const;
    
    
    
    
    
    
    bool setPoints(const QPoint &centre, int radius);
    
    
    bool setPoints(const QVector<QPoint> &vertices);
    
    
    bool setPoints(const QPoint &topLeft, const QPoint &bottomRight);

    
    
    
    
    
    
    
    bool setPoints(const QString &pointsString);
    
    
    QPolygon getAsQPolygon() const;

    
    QString getPointsAsString() const;

    
    QImage getAsQImage(int width, int height) const;

    
    vtkSmartPointer<vtkImageData> getAsVtkImageData(int width, int height) const;
    
    
    
    static DisplayShutter intersection(const QList<DisplayShutter> &shuttersList);

private:
    
    bool shapeMatchesPointsStringFormat(ShapeType shape, const QString &pointsString);

private:
    
    ShapeType m_shape;

    
    QPolygon m_shutterPolygon;
    
    
    unsigned short int m_shutterValue;
};

} 

#endif
