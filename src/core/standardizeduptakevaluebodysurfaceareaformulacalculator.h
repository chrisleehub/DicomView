#ifndef DVIEWSTANDARDIZEDUPTAKEVALUEBODYSURFACEAREAFORMULACALCULATOR_H
#define DVIEWSTANDARDIZEDUPTAKEVALUEBODYSURFACEAREAFORMULACALCULATOR_H

#include "standardizeduptakevalueformulacalculator.h"
#include "bodysurfaceareaformulacalculator.h"

namespace dview {

 
                                                                                       
  
class StandardizedUptakeValueBodySurfaceAreaFormulaCalculator : public StandardizedUptakeValueFormulaCalculator {
public:
    StandardizedUptakeValueBodySurfaceAreaFormulaCalculator();
    ~StandardizedUptakeValueBodySurfaceAreaFormulaCalculator();

protected:
    
    
    QString getNormalizationFactorUnits() const;
    
    bool normalizationFactorValueIsValid() const;
    double getNormalizationFactor();
    void gatherRequiredNormalizationFactorParameter();
    void initializeNormalizationFactorParameter();

protected:
    
    BodySurfaceAreaFormulaCalculator *m_bodySurfaceAreaCalculator;

private:
    
    double m_bodySurfaceAreaInCm2;

};

} 

#endif
