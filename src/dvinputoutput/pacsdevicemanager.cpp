#include "pacsdevicemanager.h"

#include <QString>
#include "pacsdevice.h"
#include "logging.h"
#include "inputoutputsettings.h"

namespace dview {

PacsDeviceManager::PacsDeviceManager()
{
}

PacsDeviceManager::~PacsDeviceManager()
{
}

bool PacsDeviceManager::addPACS(PacsDevice &pacs)
{
    
    bool ok = !this->isPACSConfigured(pacs);
    if (ok)
    {
        
        QList<PacsDevice> pacsList = getPACSList();
        if (pacsList.isEmpty())
        {
            
            pacs.setID(QString::number(0));
        }
        else
        {
            
            
            int highestID = 0;
            foreach (PacsDevice pacs, pacsList)
            {
                if (pacs.getID().toInt() > highestID)
                {
                    highestID = pacs.getID().toInt();
                }
            }
            pacs.setID(QString::number(highestID + 1));
        }

        Settings settings;
        settings.addListItem(InputOutputSettings::PacsListConfigurationSectionName, pacsDeviceToSettingsListItem(pacs));
    }

    return ok;
}

void PacsDeviceManager::updatePACS(PacsDevice &pacsToUpdate)
{
    
    QList<PacsDevice> pacsList = getPACSList();
    
    Settings settings;
    settings.remove(InputOutputSettings::PacsListConfigurationSectionName);

    
    
    foreach (PacsDevice device, pacsList)
    {
        if (pacsToUpdate.getID() == device.getID())
        {
            addPACS(pacsToUpdate);
        }
        else
        {
            addPACS(device);
        }
    }
}

bool PacsDeviceManager::deletePACS(const QString &pacsIDString)
{
    
    QList<PacsDevice> pacsList = getPACSList();
    
    Settings settings;
    settings.remove(InputOutputSettings::PacsListConfigurationSectionName);

    
    
    foreach (PacsDevice device, pacsList)
    {
        if (pacsIDString != device.getID())
        {
            addPACS(device);
        }
    }
    return true;
}

QList<PacsDevice> PacsDeviceManager::getPACSList(FilterPACSByService filter, bool onlyDefault)
{
    QList<PacsDevice> configuredPacsList;
    Settings settings;
    Settings::SettingListType list = settings.getList(InputOutputSettings::PacsListConfigurationSectionName);
    foreach (Settings::SettingsListItemType item, list)
    {
        PacsDevice pacs;
        pacs = settingsListItemToPacsDevice(item);
        
        if ((onlyDefault && pacs.isDefault()) || !onlyDefault)
        {
            
            if (filter == PacsDeviceManager::AllPacs ||
                (filter == PacsDeviceManager::PacsWithQueryRetrieveServiceEnabled && pacs.isQueryRetrieveServiceEnabled()) ||
                (filter == PacsDeviceManager::PacsWithStoreServiceEnabled && pacs.isStoreServiceEnabled()))
            {
                configuredPacsList << pacs;
            }
        }
    }

    return configuredPacsList;
}

PacsDevice PacsDeviceManager::getPACSDeviceByID(const QString &pacsIDString)
{
    QList<PacsDevice> pacsList = getPACSList();
    PacsDevice pacs;

    bool found = false;
    int i = 0;
    int count = pacsList.count();
    while (!found && i < count)
    {
        if (pacsIDString == pacsList.at(i).getID())
        {
            found = true;
            pacs = pacsList.at(i);
        }
        i++;
    }

    if (!found)
    {
        DEBUG_LOG("No existeix cap PACS amb aquest ID: " + pacsIDString);
        ERROR_LOG("No existeix cap PACS amb aquest ID: " + pacsIDString);
    }
    return pacs;
}

PacsDevice PacsDeviceManager::getPACSDeviceByAddressAndQueryPort(QString address, int queryRetrieveServicePort)
{
    PacsDevice pacsDeviceToReturn;

    foreach(PacsDevice pacs, getPACSList())
    {
        if (address == pacs.getAddress() && queryRetrieveServicePort == pacs.getQueryRetrieveServicePort())
        {
            pacsDeviceToReturn = pacs;
            break;
        }
    }

    if (pacsDeviceToReturn.isEmpty())
    {
        ERROR_LOG(QString("No existeix cap PACS amb aquest adreca: %1, port query: %2").arg(address, queryRetrieveServicePort));
    }

    return pacsDeviceToReturn;
}

QList<PacsDevice> PacsDeviceManager::removeDuplicateSamePACS(QList<PacsDevice> pacsDeviceList)
{
    QList<PacsDevice> pacsDeviceListWithoutDuplicates;

    foreach (PacsDevice pacsDevice, pacsDeviceList)
    {
        if (!isAddedSamePacsDeviceInList(pacsDeviceListWithoutDuplicates, pacsDevice))
        {
            pacsDeviceListWithoutDuplicates.append(pacsDevice);
        }
    }

    return pacsDeviceListWithoutDuplicates;
}

bool PacsDeviceManager::isAddedSamePacsDeviceInList(QList<PacsDevice> pacsDeviceList, PacsDevice pacsDevice)
{
    foreach (PacsDevice pacsDeviceInList, pacsDeviceList)
    {
        if (pacsDeviceInList.isSamePacsDevice(pacsDevice))
        {
            return true;
        }
    }

    return false;
}

bool PacsDeviceManager::isPACSConfigured(const PacsDevice &pacs)
{
    QList<PacsDevice> pacsList = getPACSList();

    foreach (PacsDevice pacsDevice, pacsList)
    {
        if (pacsDevice.getAETitle() == pacs.getAETitle() &&
            pacsDevice.getQueryRetrieveServicePort() == pacs.getQueryRetrieveServicePort() &&
            pacsDevice.getAddress() == pacs.getAddress())
        {
            return true;
        }
    }

    return false;
}

Settings::SettingsListItemType PacsDeviceManager::pacsDeviceToSettingsListItem(const PacsDevice &pacsDevice)
{
    Settings::SettingsListItemType item;

    item["ID"] = pacsDevice.getID();
    item["AETitle"] = pacsDevice.getAETitle();
    item["PacsPort"] = QString::number(pacsDevice.getQueryRetrieveServicePort());
    item["Location"] = pacsDevice.getLocation();
    item["Institution"] = pacsDevice.getInstitution();
    item["PacsHostname"] = pacsDevice.getAddress();
    item["Description"] = pacsDevice.getDescription();
    item["QueryRetrieveServiceEnabled"] = pacsDevice.isQueryRetrieveServiceEnabled();
    item["StoreServiceEnabled"] = pacsDevice.isStoreServiceEnabled();
    item["StoreServicePort"] = QString::number(pacsDevice.getStoreServicePort());

    return item;
}

PacsDevice PacsDeviceManager::settingsListItemToPacsDevice(const Settings::SettingsListItemType &item)
{
    PacsDevice pacsDevice;
    
    pacsDevice.setID(item.value("ID").toString());
    pacsDevice.setAETitle(item.value("AETitle").toString());
    pacsDevice.setLocation(item.value("Location").toString());
    pacsDevice.setInstitution(item.value("Institution").toString());
    pacsDevice.setAddress(item.value("PacsHostname").toString());
    pacsDevice.setDescription(item.value("Description").toString());

    
    
    

    if (!item.contains("QueryRetrieveServiceEnabled"))
    {
        
        pacsDevice.setQueryRetrieveServiceEnabled(true);
        pacsDevice.setQueryRetrieveServicePort(item.value("PacsPort").toInt());
    }
    else
    {
        pacsDevice.setQueryRetrieveServiceEnabled(item.value("QueryRetrieveServiceEnabled").toBool());

        if (pacsDevice.isQueryRetrieveServiceEnabled())
        {
            pacsDevice.setQueryRetrieveServicePort(item.value("PacsPort").toInt());
        }
    }

    if (!item.contains("StoreServiceEnabled"))
    {
        
        
        pacsDevice.setStoreServiceEnabled(true);
        pacsDevice.setStoreServicePort(item.value("PacsPort").toInt());
    }
    else
    {
        pacsDevice.setStoreServiceEnabled (item.value("StoreServiceEnabled").toBool());

        if (pacsDevice.isStoreServiceEnabled())
        {
            pacsDevice.setStoreServicePort(item.value("StoreServicePort").toInt());
        }
    }

    return pacsDevice;
}
};
