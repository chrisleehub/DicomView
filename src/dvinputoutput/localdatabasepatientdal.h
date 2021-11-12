#ifndef DVIEWLOCALDATABASEPATIENTDAL_H
#define DVIEWLOCALDATABASEPATIENTDAL_H

#include "localdatabasebasedal.h"

namespace dview {

class DicomMask;
class Patient;

 
                                                                                        
  
class LocalDatabasePatientDAL : public LocalDatabaseBaseDAL {

public:
    LocalDatabasePatientDAL(DatabaseConnection &databaseConnection);

    
    bool insert(Patient *patient);

    
    bool update(const Patient *patient);

    
    bool del(qlonglong patientID);

    
    QList<Patient*> query(const DicomMask &mask);

};

}

#endif
