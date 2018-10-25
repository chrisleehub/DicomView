#ifndef DVIEWKEYIMAGENOTEFILLERSTEP_H
#define DVIEWKEYIMAGENOTEFILLERSTEP_H

#include "patientfillerstep.h"

namespace dview {

class Patient;
class Series;

 
                                                                                                                                                          
                                                         
   
class KeyImageNoteFillerStep : public PatientFillerStep {
public:
    KeyImageNoteFillerStep();

    ~KeyImageNoteFillerStep();

private:
    
    void processKeyImageNote();
};

}

#endif
