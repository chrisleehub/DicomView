#ifndef DVIEW_ENCAPSULATEDDOCUMENTFILLERSTEP_H
#define DVIEW_ENCAPSULATEDDOCUMENTFILLERSTEP_H

#include "patientfillerstep.h"

namespace dview {

 
                                                                                                                   
  
class EncapsulatedDocumentFillerStep : public PatientFillerStep {

public:

    EncapsulatedDocumentFillerStep();
    virtual ~EncapsulatedDocumentFillerStep();

    virtual bool fillIndividually() override;

};

} 

#endif 
