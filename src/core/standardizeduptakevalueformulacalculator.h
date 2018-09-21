#ifndef DVIEWSTANDARDIZEDUPTAKEVALUEBASEFORMULACALCULATOR_H
#define DVIEWSTANDARDIZEDUPTAKEVALUEBASEFORMULACALCULATOR_H

#include "formulacalculator.h"
#include "standardizeduptakevalueformula.h"
#include "decaycorrectionfactorformulacalculator.h"

namespace dview {

 
                                                

                                                             
  
class StandardizedUptakeValueFormulaCalculator : public StandardizedUptakeValueFormula, public FormulaCalculator {
public:
    StandardizedUptakeValueFormulaCalculator();
    virtual ~StandardizedUptakeValueFormulaCalculator();

    
    void setActivityConcentrationInImageUnits(double activityConcentration);
    
    
    bool canCompute();
    
    
    
    double compute();

protected:
    
    virtual bool normalizationFactorValueIsValid() const = 0;
    
    
    virtual double getNormalizationFactor() = 0;

    
    virtual void gatherRequiredNormalizationFactorParameter() = 0;
    
    
    virtual void initializeNormalizationFactorParameter() = 0;

private:
    
    void gatherRequiredParameters();
    
    
    bool parameterValuesAreValid() const;
    
    
    void initializeCommonFormulaComponentParameters();
    bool commonFormulaComponentParameterValuesAreValid() const;
    void gatherRequiredCommonFormulaComponentParameters();
    void gatherRequiredCommonFormulaComponentParameters(DICOMTagReader *tagReader);

protected:
    
    DecayCorrectionFactorFormulaCalculator *m_decayCorrectionCalculator;

private:
    
    double m_activityConcentrationInImageUnits;

    
    
    double m_injectedDoseInBq;

    
    
    QString m_pixelValueUnits;

    
    double m_decayCorrectionFactor;

    
    double m_philipsConversionFactorToBqMl;
};

} 

#endif
