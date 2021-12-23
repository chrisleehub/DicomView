#ifndef DVIEWSTANDARDIZEDUPTAKEVALUEBODYWEIGHTFORMULACALCULATOR_H
#define DVIEWSTANDARDIZEDUPTAKEVALUEBODYWEIGHTFORMULACALCULATOR_H

#include "standardizeduptakevalueformulacalculator.h"

namespace dview {

 
                                                                                 
  
class StandardizedUptakeValueBodyWeightFormulaCalculator : public StandardizedUptakeValueFormulaCalculator {
public:
    StandardizedUptakeValueBodyWeightFormulaCalculator();
    ~StandardizedUptakeValueBodyWeightFormulaCalculator();

protected:
    
    
    QString getNormalizationFactorUnits() const;
    
    bool normalizationFactorValueIsValid() const;
    double getNormalizationFactor();
    void gatherRequiredNormalizationFactorParameter();
    void initializeNormalizationFactorParameter();

private:
    
    void gatherRequiredNormalizationFactorParameter(DICOMTagReader *tagReader);

private:
    
    int m_bodyWeightInGr;
};

} 

#endif
