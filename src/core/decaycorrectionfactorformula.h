#ifndef DVIEWDECAYCORRECTIONFACTORFORMULA_H
#define DVIEWDECAYCORRECTIONFACTORFORMULA_H

#include "formula.h"

namespace dview {

 
                                                                                      
  
class DecayCorrectionFactorFormula : public Formula {
public:
    DecayCorrectionFactorFormula();
    ~DecayCorrectionFactorFormula();

    double compute(double radionuclideHalfLifeInSeconds, double timeLapseInSeconds);
};

} 

#endif
