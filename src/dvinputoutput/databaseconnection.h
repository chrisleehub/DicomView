#ifndef DVIEWDATABASECONNECTION_H
#define DVIEWDATABASECONNECTION_H

#include <QString>

class QSqlDatabase;
class QSqlError;

namespace dview {

 
                                                                               
  
                                                                                                                         
  
class DatabaseConnection {

public:
    
    enum SqliteError { SqliteOk = 0, SqliteError = 1, SqliteBusy = 5, SqliteLocked = 6, SqliteCorrupt = 11, SqliteEmpty = 16, SqliteSchema = 17,
                       SqliteConstraint = 19, SqliteMismatch = 20, SqliteNotADb = 26 };

    DatabaseConnection();
    ~DatabaseConnection();

    
    void setDatabasePath(const QString &databasePath);

    
    QSqlDatabase getConnection();

    
    QSqlError getLastError();
    
    QString getLastErrorMessage();

    
    void beginTransaction();
    
    void commitTransaction();
    
    void rollbackTransaction();

private:
    
    void open();

    
    void close();

    
    bool isConnected();

    
    DatabaseConnection(const DatabaseConnection&) = delete;
    DatabaseConnection(DatabaseConnection&&) = delete;
    DatabaseConnection& operator =(const DatabaseConnection&) = delete;
    DatabaseConnection&& operator =(DatabaseConnection&&) = delete;

private:
    
    QString m_databasePath;
    
    QString m_connectionName;

};

} 

#endif
