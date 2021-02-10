#ifndef PATIENTCOMPARER_H
#define PATIENTCOMPARER_H

#include <QHash>

namespace dview {

class Patient;

 
                                                                                                                                                               
                                                    
  
class PatientComparer {

public:

    
    
    bool areSamePatient(const Patient *patient1, const Patient *patient2);

private:

    
    virtual bool askUserIfAreSamePatient(const Patient *patient1, const Patient *patient2) const;

private:

    
    QHash<QString, bool> m_patientsSimilarityUserDecision;

};

} 

#endif 
