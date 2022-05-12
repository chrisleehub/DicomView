#include "keyimagenotefillerstep.h"
#include "logging.h"
#include "patientfillerinput.h"
#include "patient.h"
#include "study.h"
#include "series.h"
#include "dicomtagreader.h"

namespace dview {

KeyImageNoteFillerStep::KeyImageNoteFillerStep()
 : PatientFillerStep()
{
}

KeyImageNoteFillerStep::~KeyImageNoteFillerStep()
{
}

void KeyImageNoteFillerStep::processKeyImageNote()
{
    DICOMTagReader dicomReader;
    bool ok = false;

    if (ok)
    {
        
        DEBUG_LOG("Pendent d'implementació!");
    }


}

}
