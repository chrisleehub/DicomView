#ifndef DVIEWPIXELSPACINGSCHEMEPROPERTYSELECTOR_H
#define DVIEWPIXELSPACINGSCHEMEPROPERTYSELECTOR_H

#include <QString>

#include "pixelspacing2d.h"

namespace dview {

class Image;

 
                                                                                                                              
                                                                                                                   
                                                                                   
                                                                                                                                  
                                                                                                                 
  
class PixelSpacingSchemePropertySelector {
public:
    PixelSpacingSchemePropertySelector();
    ~PixelSpacingSchemePropertySelector();

protected:
    
    void execute(const Image *image);
    
    
    virtual void runPixelSpacingSelector() = 0;
    virtual void runImagerPixelSpacingWithMagnificationFactorSelector() = 0;
    virtual void runImagerPixelSpacingSelector() = 0;
    virtual void runEqualPixelSpacingAndImagerPixelSpacingSelector() = 0;
    virtual void runDifferentPixelSpacingAndImagerPixelSpacingSelector() = 0;
    virtual void runNoSpacingPresentSelector() = 0;

private:
    
    void initialize(const Image *image);

protected:
    
    QString m_modality;
    PixelSpacing2D m_pixelSpacing;
    PixelSpacing2D m_imagerPixelSpacing;
    bool m_pixelSpacingIsPresent;
    bool m_imagerPixelSpacingIsPresent;
    double m_estimatedRadiographicMagnificationFactor;
    
};

} 

#endif
