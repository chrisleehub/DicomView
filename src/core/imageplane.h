#ifndef DVIEWIMAGEPLANE_H
#define DVIEWIMAGEPLANE_H

#include "imageorientation.h"
#include "pixelspacing2d.h"
#include "vector3.h"

namespace dview {

class Image;

 
                                                                        
  
                                                                                                              
  
class ImagePlane {

public:
    ImagePlane();

    
    const ImageOrientation& getImageOrientation() const;
    
    void setImageOrientation(ImageOrientation imageOrientation);

    
    const Vector3& getOrigin() const;
    
    void setOrigin(Vector3 origin);
    
    void setOrigin(double x, double y, double z);

    
    const PixelSpacing2D& getSpacing() const;
    
    void setSpacing(PixelSpacing2D spacing);

    
    double getRowLength() const;
    
    void setRowLength(double length);

    
    double getColumnLength() const;
    
    void setColumnLength(double length);

    
    double getThickness() const;
    
    void setThickness(double thickness);

    
    Vector3 getCenter() const;
    
    void setCenter(const Vector3 &center);
    
    void setCenter(double x, double y, double z);

    
    void fillFromImage(const Image *image);

    bool operator ==(const ImagePlane &imagePlane) const;
    bool operator !=(const ImagePlane &imagePlane) const;

    
    enum CornersLocation { Central, Upper, Lower };

    
    struct Corners
    {
        CornersLocation location;
        Vector3 topLeft, topRight, bottomRight, bottomLeft;
    };

    
    Corners getCorners(CornersLocation location) const;
    
    Corners getCentralCorners() const;
    
    Corners getUpperCorners() const;
    
    Corners getLowerCorners() const;

    
    QString toString(bool verbose = false) const;

    
    
    
    
    
    
    
    bool getIntersections(const ImagePlane *plane, Vector3 &intersectionPoint1, Vector3 &intersectionPoint2, CornersLocation cornersLocation = Upper) const;

    
    double getDistanceToPoint(const Vector3 &point) const;
    
    
    
    
    Vector3 projectPoint(Vector3 point, bool vtkReconstructionHack = false) const;

private:
    
    ImageOrientation m_imageOrientation;
    
    Vector3 m_origin;
    
    PixelSpacing2D m_spacing;
    
    double m_rowLength;
    
    double m_columnLength;
    
    double m_thickness;

};

}

#endif
