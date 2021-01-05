#ifndef DVIEWLOCALDATABASESERIESDAL_H
#define DVIEWLOCALDATABASESERIESDAL_H

#include "localdatabasebasedal.h"

namespace dview {

class DicomMask;
class Series;

 
                                                                                     
  
class LocalDatabaseSeriesDAL : public LocalDatabaseBaseDAL {

public:
    LocalDatabaseSeriesDAL(DatabaseConnection &databaseConnection);

    
    bool insert(const Series *series);

    
    bool update(const Series *series);

    
    
    bool del(const DicomMask &mask);

    
    QList<Series*> query(const DicomMask &mask);

    
    int count(const DicomMask &mask);

    
    bool exists(const QString &seriesInstanceUid);

private:
    
    static Series* getSeries(const QSqlQuery &query);

};

}

#endif
