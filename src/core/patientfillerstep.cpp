#include "patientfillerstep.h"

#include "image.h"
#include "series.h"

namespace dview {

PatientFillerStep::PatientFillerStep()
    : m_input(nullptr)
{
}

PatientFillerStep::~PatientFillerStep()
{
}

void PatientFillerStep::setInput(PatientFillerInput *input)
{
    m_input = input;
}

bool PatientFillerStep::fillIndividually()
{
    return false;
}

void PatientFillerStep::postProcessing()
{
}

bool PatientFillerStep::isImageSeries(const Series *series)
{
    return Image::getSupportedModalities().contains(series->getModality());
}

bool PatientFillerStep::isKeyImageNoteSeries(const Series *series)
{
    return series->getModality() == "KO";
}

bool PatientFillerStep::isPresentationStateSeries(const Series *series)
{
    return series->getModality() == "PR";
}

}
