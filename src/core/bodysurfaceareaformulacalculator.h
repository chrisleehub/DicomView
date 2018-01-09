#ifndef DVIEWBODYSURFACEAREAFORMULACALCULATOR_H
#define DVIEWBODYSURFACEAREAFORMULACALCULATOR_H

#include "bodysurfaceareaformula.h"
#include "formulacalculator.h"

namespace dview {

 
                                                                
                                                                                                 
 
class BodySurfaceAreaFormulaCalculator : public BodySurfaceAreaFormula, public FormulaCalculator {
public:
    BodySurfaceAreaFormulaCalculator();
    virtual ~BodySurfaceAreaFormulaCalculator();

    bool canCompute();
    double compute();

private:
    void initializeParameters();
    
    bool parameterValuesAreValid() const;

    void gatherRequiredParameters();
    void gatherRequiredParameters(Image *image);
    void gatherRequiredParameters(DICOMTagReader *tagReader);

private:
    int m_patientsWeightInKg;
    int m_patientsHeightInCm;
};

} 

#endif
