#ifndef DVIEWBODYSURFACEAREAFORMULA_H
#define DVIEWBODYSURFACEAREAFORMULA_H

#include "formula.h"

namespace dview {

 
                                                       
    
                                                                                                                                   
                                                                       
  
class BodySurfaceAreaFormula : public Formula {
public:
    BodySurfaceAreaFormula();
    virtual ~BodySurfaceAreaFormula();

    static QString getUnits();

    double compute(int patientsHeightInCm, int patientsWeightInKg);
};

} 

#endif
