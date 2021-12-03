#ifndef DVIEWPACSDEVICEMANAGER_H
#define DVIEWPACSDEVICEMANAGER_H

#include <QList>
#include "pacsdevice.h"
#include "settings.h"

namespace dview {

 
                                                                                                                          
                                                                                    
   
class PacsDeviceManager {

public:
    enum FilterPACSByService { AllPacs, PacsWithQueryRetrieveServiceEnabled, PacsWithStoreServiceEnabled };

    PacsDeviceManager();
    ~PacsDeviceManager();

    
    
    
    bool addPACS(PacsDevice &pacs);

    
    
    void updatePACS(PacsDevice &pacs);

    
    
    
    bool deletePACS(const QString &pacsID);

    
    
    
    QList<PacsDevice> getPACSList(FilterPACSByService filter = AllPacs, bool onlyDefault = false);

    
    
    
    PacsDevice getPACSDeviceByID(const QString &pacsID);

    
    
    PacsDevice getPACSDeviceByAddressAndQueryPort(QString address, int queryPort);

    
    static QList<PacsDevice> removeDuplicateSamePACS(QList<PacsDevice> pacsDeviceList);

    
    
    static bool isAddedSamePacsDeviceInList(QList<PacsDevice> pacsDeviceList, PacsDevice pacsDevice);

private:
    
    
    
    bool isPACSConfigured(const PacsDevice &pacs);

    
    Settings::SettingsListItemType pacsDeviceToSettingsListItem(const PacsDevice &parameters);

    
    PacsDevice settingsListItemToPacsDevice(const Settings::SettingsListItemType &item);
};

};

#endif
