#ifndef DVIEWLOCALDATABASEUTILDAL_H
#define DVIEWLOCALDATABASEUTILDAL_H

#include "localdatabasebasedal.h"

namespace dview {

 
                                                                                                                                  
  
class LocalDatabaseUtilDAL : public LocalDatabaseBaseDAL {

public:
    LocalDatabaseUtilDAL(DatabaseConnection &databaseConnection);

    
    bool compact();

    
    int getDatabaseRevision();

    
    bool updateDatabaseRevision(int databaseRevision);

};

}

#endif
