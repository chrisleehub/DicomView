#ifndef DVIEWMEASURECOMPUTER_H
#define DVIEWMEASURECOMPUTER_H

namespace dview {

class Image;
class PixelSpacing2D;

 
                                                   
                                                                                                                                      
                                                                                                                                                  
  
class MeasureComputer {
public:
    MeasureComputer();
    virtual ~MeasureComputer();

    
    virtual double computeMeasure(Image *image, double dataSpacing[3]) = 0;

    
    virtual double computeMeasureExplicit(double dataSpacing[3], const PixelSpacing2D &desiredSpacing) = 0;

    
    virtual int getMeasureDimensions() = 0;

    
    double* amendCoordinate(double coordinate[3], double coordinateSpacing[3], const PixelSpacing2D &amenderSpacing);

protected:
    
    
    
    PixelSpacing2D getMeasureSpacing(Image *image, double dataSpacing[3]);
};

} 

#endif
