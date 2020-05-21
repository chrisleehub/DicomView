#ifndef DVIEWSTANDARDIZEDUPTAKEVALUEFORMULA_H
#define DVIEWSTANDARDIZEDUPTAKEVALUEFORMULA_H

#include "formula.h"

namespace dview {

 
                                       
                                                                                                
                                                                                                                                                         
  
class StandardizedUptakeValueFormula : public Formula {
public:
    StandardizedUptakeValueFormula();
    ~StandardizedUptakeValueFormula();

    
    QString getUnits() const;

    
    double compute(double activityConcentrationInBqMl, double injectedDoseInBq, double decayCorrectionFactor, double normalizationFactor = 1.0);

protected:
    
    virtual QString getNormalizationFactorUnits() const = 0;
    
private:
    
    double computeCommonFormulaComponent(double activityConcentrationInBqMl, double injectedDoseInBq, double decayCorrectionFactor);

    
    QString getCommonFormulaComponentUnits() const;
};

} 

#endif
