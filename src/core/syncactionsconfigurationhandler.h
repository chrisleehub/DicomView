#ifndef DVIEWSYNCACTIONSCONFIGURATIONHANDLER_H
#define DVIEWSYNCACTIONSCONFIGURATIONHANDLER_H

#include <QList>

class QString;

namespace dview {

class SyncActionsConfiguration;
class SyncActionMetaData;

 
                                                                                                                       
                                                                               
  
class SyncActionsConfigurationHandler {
public:
    SyncActionsConfigurationHandler();
    ~SyncActionsConfigurationHandler();

    
    
    SyncActionsConfiguration* getConfiguration(const QString &context);

    
    void saveConfiguration(SyncActionsConfiguration *configuration, const QString &context);
    
    
    static SyncActionsConfiguration* getDefaultSyncActionsConfiguration();

private:
    
    QString getFormattedSettingName(const QString &context);

    
    static QList<SyncActionMetaData> getRegisteredSyncActions();
};

} 

#endif
