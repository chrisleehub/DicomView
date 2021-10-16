#ifndef DVIEWPRESENTATIONSTATEFILLERSTEP_H
#define DVIEWPRESENTATIONSTATEFILLERSTEP_H

#include "patientfillerstep.h"

namespace dview {

class Patient;
class Series;

 
                                                                                                                                         
                                                                                        
   
class PresentationStateFillerStep : public PatientFillerStep {
public:
    PresentationStateFillerStep();

    ~PresentationStateFillerStep();

private:
    
    void processPresentationState();

};

}

#endif
