#ifndef DVIEWPREFERREDPIXELSPACINGSELECTOR_H
#define DVIEWPREFERREDPIXELSPACINGSELECTOR_H

#include "pixelspacingschemepropertyselector.h"

namespace dview {

 
                                                            
                                                                                                                                 
  
class PreferredPixelSpacingSelector : public PixelSpacingSchemePropertySelector {
public:
    PreferredPixelSpacingSelector();
    ~PreferredPixelSpacingSelector();

    PixelSpacing2D getPreferredPixelSpacing(const Image *image);

protected:
    void runPixelSpacingSelector();
    void runImagerPixelSpacingWithMagnificationFactorSelector();
    void runImagerPixelSpacingSelector();
    void runEqualPixelSpacingAndImagerPixelSpacingSelector();
    void runDifferentPixelSpacingAndImagerPixelSpacingSelector();
    void runNoSpacingPresentSelector();

private:
    PixelSpacing2D m_preferredSpacing;
};

} 

#endif
