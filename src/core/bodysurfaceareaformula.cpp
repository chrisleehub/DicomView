#include "bodysurfaceareaformula.h"
#include <QtCore/qmath.h>

namespace dview {

BodySurfaceAreaFormula::BodySurfaceAreaFormula()
{
}

BodySurfaceAreaFormula::~BodySurfaceAreaFormula()
{
}

QString BodySurfaceAreaFormula::getUnits()
{
    return "cm2";
}

double BodySurfaceAreaFormula::compute(int patientsHeightInCm, int patientsWeightInKg)
{
    return 71.84 * pow(patientsHeightInCm, 0.725) * qPow(patientsWeightInKg, 0.425);
}

} 
