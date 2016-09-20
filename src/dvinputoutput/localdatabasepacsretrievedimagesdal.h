#ifndef LOCALDATABASEPACSDEVICEDAL_H
#define LOCALDATABASEPACSDEVICEDAL_H

#include "localdatabasebasedal.h"

namespace dview {

class PacsDevice;

 
                                                                                                                                                    
  
class LocalDatabasePACSRetrievedImagesDAL : public LocalDatabaseBaseDAL {

public:
    LocalDatabasePACSRetrievedImagesDAL(DatabaseConnection &databaseConnection);

    
    qlonglong insert(const PacsDevice &pacsDevice);

    
    PacsDevice query(qlonglong pacsId);

    
    PacsDevice query(const QString &aeTitle, const QString &address, int queryPort);

private:
    
    PacsDevice query(QSqlQuery &query);

};

}

#endif 
