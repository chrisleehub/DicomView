#ifndef DVIEWLOCALDATABASESTUDY_H
#define DVIEWLOCALDATABASESTUDY_H

#include "localdatabasebasedal.h"

#include <QDate>

namespace dview {

class DicomMask;
class Patient;
class Study;

 
                                                                                     
  
class LocalDatabaseStudyDAL : public LocalDatabaseBaseDAL {

public:
    LocalDatabaseStudyDAL(DatabaseConnection &databaseConnection);

    
    bool insert(const Study *study, const QDate &lastAccessDate);

    
    bool update(const Study *study, const QDate &lastAccessDate);

    
    bool del(const DicomMask &mask);

    
    
    QList<Study*> query(const DicomMask &mask, const QDate &accessedBefore = QDate(), const QDate &accessedAfter = QDate());

    
    
    QList<Study*> queryOrderByLastAccessDate(const DicomMask &mask, const QDate &accessedBefore = QDate(), const QDate &accessedAfter = QDate());

    
    
    
    QList<Patient*> queryPatientStudy(const DicomMask &mask, const QDate &accessedBefore = QDate(), const QDate &accessedAfter = QDate());

    
    bool exists(const QString &studyInstanceUID);

    
    
    qlonglong getPatientIDFromStudyInstanceUID(const QString &studyInstanceUID);

private:
    
    static Study* getStudy(const QSqlQuery &query);

    
    static Patient* getPatient(const QSqlQuery &query);

    
    
    QList<Study*> query(const DicomMask &mask, const QDate &accessedBefore, const QDate &accessedAfter, const QString &orderBy);

};

}

#endif
