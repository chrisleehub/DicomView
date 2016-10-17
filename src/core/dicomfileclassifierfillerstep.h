#ifndef DVIEWDICOMFILECLASSIFIERFILLERSTEP_H
#define DVIEWDICOMFILECLASSIFIERFILLERSTEP_H

#include "patientfillerstep.h"

namespace dview {

 
                                                                                                        
  
class DICOMFileClassifierFillerStep : public PatientFillerStep {

public:
    DICOMFileClassifierFillerStep();
    virtual ~DICOMFileClassifierFillerStep();

    
    virtual bool fillIndividually() override;

};

}

#endif
