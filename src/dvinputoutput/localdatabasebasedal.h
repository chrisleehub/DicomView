#ifndef DVIEWLOCALDATABASEBASEDAL_H
#define DVIEWLOCALDATABASEBASEDAL_H

#include <QSqlError>

class QSqlQuery;
class QVariant;

namespace dview {

class DatabaseConnection;

 
                                                                                             
  
class LocalDatabaseBaseDAL {

public:
    LocalDatabaseBaseDAL(DatabaseConnection &databaseConnection);

    
    const QSqlError& getLastError() const;

    
    static QString convertToQString(const QChar &qchar);

protected:
    
    static QString convertToQString(const QVariant &text);

    
    static void logError(const QSqlQuery &query);

    
    QSqlQuery getNewQuery();

    
    bool executeSql(const QString &sql);

    
    bool executeQueryAndLogError(QSqlQuery &query);

protected:
    
    DatabaseConnection &m_databaseConnection;

    
    QSqlError m_lastError;

};

}

#endif
