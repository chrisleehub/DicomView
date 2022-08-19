#ifndef DVIEWLEANBODYMASSFORMULACALCULATOR_H
#define DVIEWLEANBODYMASSFORMULACALCULATOR_H

#include "leanbodymassformula.h"
#include "formulacalculator.h"

namespace dview {

 
                                                          
                                                                                                      
 
class LeanBodyMassFormulaCalculator : public LeanBodyMassFormula, public FormulaCalculator {
public:
    LeanBodyMassFormulaCalculator();
    ~LeanBodyMassFormulaCalculator();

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
    QString m_patientsSex;
};

} 

#endif
