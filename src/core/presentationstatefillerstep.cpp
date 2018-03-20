#include "presentationstatefillerstep.h"
#include "logging.h"
#include "patientfillerinput.h"
#include "patient.h"
#include "study.h"
#include "series.h"
#include "dicomtagreader.h"

namespace dview {

PresentationStateFillerStep::PresentationStateFillerStep()
 : PatientFillerStep()
{
}

PresentationStateFillerStep::~PresentationStateFillerStep()
{
}

void PresentationStateFillerStep::processPresentationState()
{
    DICOMTagReader dicomReader;
    bool ok = false;

    if (ok)
    {
        
        DEBUG_LOG("Pendent d'implementació!");
    }


}

}
