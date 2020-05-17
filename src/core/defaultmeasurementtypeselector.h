#ifndef DVIEWDEFAULTMEASUREMENTTYPESELECTOR_H
#define DVIEWDEFAULTMEASUREMENTTYPESELECTOR_H

#include "pixelspacingschemepropertyselector.h"
#include "measurementmanager.h"

namespace dview {

 
                                                             
                                                                                                                                 
  
class DefaultMeasurementTypeSelector : public PixelSpacingSchemePropertySelector {
public:
    DefaultMeasurementTypeSelector();
    ~DefaultMeasurementTypeSelector();
    
     MeasurementManager::MeasurementType getDefaultMeasurementType(const Image *image);

protected:
    void runPixelSpacingSelector();
    void runImagerPixelSpacingWithMagnificationFactorSelector();
    void runImagerPixelSpacingSelector();
    void runEqualPixelSpacingAndImagerPixelSpacingSelector();
    void runDifferentPixelSpacingAndImagerPixelSpacingSelector();
    void runNoSpacingPresentSelector();

private:
    MeasurementManager::MeasurementType m_defaultMeasurementType;
};

} 

#endif
