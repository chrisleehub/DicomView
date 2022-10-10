#ifndef DVIEWDATABASEINSTALLATION_H
#define DVIEWDATABASEINSTALLATION_H

#include <QString>

namespace dview {

class DatabaseConnection;

 
                                                                                                                                                             
                      
  
class DatabaseInstallation {

public:
    DatabaseInstallation();
    ~DatabaseInstallation();

    
    
    
    bool checkDatabase();

    
    bool reinstallDatabase();

    
    bool createDatabase(DatabaseConnection &databaseConnection);

    
    const QString& getErrorMessage() const;

private:
    
    
    bool checkLocalImagePath();

    
    
    bool checkDatabasePath();

    
    
    bool checkDatabaseFile();

    
    
    
    bool checkDatabaseRevision();

    
    bool createLocalImagePath();

    
    bool createDatabasePath();

    
    bool createDatabaseFile();

    
    
    bool deleteLocalImagesAndReinstallDatabase();

    
    bool userWantsToReinstallDatabase() const;

private:
    
    QString m_errorMessage;

};

} 

#endif
