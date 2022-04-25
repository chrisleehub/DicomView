#ifndef DVIEW_NONDICOMFILECLASSIFIERFILLERSTEP_H
#define DVIEW_NONDICOMFILECLASSIFIERFILLERSTEP_H

#include "patientfillerstep.h"

namespace dview {

 
                                                                                                               
  
class NonDicomFileClassifierFillerStep : public PatientFillerStep {

public:
    NonDicomFileClassifierFillerStep();
    virtual ~NonDicomFileClassifierFillerStep();

    bool fillIndividually() override;

};

} 

#endif 
