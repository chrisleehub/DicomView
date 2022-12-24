#include "studylayoutconfigsettingsmanager.h"

#include "studylayoutconfigsettingsconverter.h"
#include "studylayoutconfig.h"
#include "coresettings.h"
#include "logging.h"

namespace dview {

StudyLayoutConfigSettingsManager::StudyLayoutConfigSettingsManager()
{
}

StudyLayoutConfigSettingsManager::~StudyLayoutConfigSettingsManager()
{
}

QList<StudyLayoutConfig> StudyLayoutConfigSettingsManager::getConfigList() const
{
    StudyLayoutConfigSettingsConverter settingsConverter;
    QList<StudyLayoutConfig> configList;
    Settings settings;
    Settings::SettingListType list = settings.getList(CoreSettings::StudyLayoutConfigList);
    foreach (Settings::SettingsListItemType item, list)
    {
        StudyLayoutConfig config;
        config = settingsConverter.fromSettingsListItem(item);
        configList << config;
    }

    return configList;
}

bool StudyLayoutConfigSettingsManager::addItem(const StudyLayoutConfig &config)
{
    bool ok = true;
    QList<StudyLayoutConfig> configsList = getConfigList();
    foreach (const StudyLayoutConfig &item, configsList)
    {
        if (item.getModality() == config.getModality())
        {
            ok = false;
            break;
        }
    }

    if (ok)
    {
        StudyLayoutConfigSettingsConverter settingsConverter;
        Settings settings;
        settings.addListItem(CoreSettings::StudyLayoutConfigList, settingsConverter.toSettingsListItem(config));
    }
    else
    {
        DEBUG_LOG("Ja existeix una configuració de layout automàtic per aquesta modalitat: " + config.getModality() + ". No s'afegirà.");
    }

    return ok;
}

bool StudyLayoutConfigSettingsManager::updateItem(const StudyLayoutConfig &config)
{
    bool updated = false;
    
    QList<StudyLayoutConfig> configList = getConfigList();
    
    Settings settings;
    settings.remove(CoreSettings::StudyLayoutConfigList);

    
    
    foreach (const StudyLayoutConfig &currentConfig, configList)
    {
        if (config.getModality() == currentConfig.getModality())
        {
            addItem(config);
            updated = true;
        }
        else
        {
            addItem(currentConfig);
        }
    }

    return updated;
}

bool StudyLayoutConfigSettingsManager::deleteItem(const StudyLayoutConfig &config)
{
    bool deleted = false;
    
    QList<StudyLayoutConfig> configList = getConfigList();
    
    Settings settings;
    settings.remove(CoreSettings::StudyLayoutConfigList);

    
    
    foreach (const StudyLayoutConfig &currentConfig, configList)
    {
        if (config.getModality() != currentConfig.getModality())
        {
            addItem(currentConfig);
        }
        else
        {
            deleted = true;
        }
    }
    
    return deleted;
}

}
