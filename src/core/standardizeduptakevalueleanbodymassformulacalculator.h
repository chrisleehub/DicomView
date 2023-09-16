#ifndef DVIEWSTANDARDIZEDUPTAKEVALUELEANBODYMASSFORMULACALCULATOR_H
#define DVIEWSTANDARDIZEDUPTAKEVALUELEANBODYMASSFORMULACALCULATOR_H

#include "standardizeduptakevalueformulacalculator.h"
#include "leanbodymassformulacalculator.h"

namespace dview {

 
                                                                                    
  
class StandardizedUptakeValueLeanBodyMassFormulaCalculator : public StandardizedUptakeValueFormulaCalculator {
public:
    StandardizedUptakeValueLeanBodyMassFormulaCalculator();
    ~StandardizedUptakeValueLeanBodyMassFormulaCalculator();

protected:
    
    
    QString getNormalizationFactorUnits() const;
    
    bool normalizationFactorValueIsValid() const;
    double getNormalizationFactor();
    void gatherRequiredNormalizationFactorParameter();
    void initializeNormalizationFactorParameter();

protected:
    
    LeanBodyMassFormulaCalculator *m_leanBodyMassCalculator;

private:
    
    double m_leanBodyMassInGr;
    
};

} 

#endif
