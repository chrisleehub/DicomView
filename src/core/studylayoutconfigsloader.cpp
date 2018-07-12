#include "studylayoutconfigsloader.h"

#include "studylayoutconfig.h"
#include "studylayoutconfigsettingsmanager.h"

#include <QStringList>

namespace dview {

StudyLayoutConfigsLoader::StudyLayoutConfigsLoader()
{
}

StudyLayoutConfigsLoader::~StudyLayoutConfigsLoader()
{
}

void StudyLayoutConfigsLoader::load()
{
    
    QStringList modalitiesToLoadDefaultConfig;
    modalitiesToLoadDefaultConfig << "CR" << "CT" << "DX" << "ES" << "MG" << "MR" << "NM" << "OP" << "PT" << "RF" << "SC" << "US" << "XA" << "XC";

    StudyLayoutConfigSettingsManager settingsManager;
    QList<StudyLayoutConfig> configuredModalities = settingsManager.getConfigList();

    foreach (const StudyLayoutConfig &config, configuredModalities)
    {
        
        modalitiesToLoadDefaultConfig.removeAll(config.getModality());
    }

    
    foreach (const QString &modality, modalitiesToLoadDefaultConfig)
    {
        settingsManager.addItem(getDefaultConfigForModality(modality));
    }
}

StudyLayoutConfig StudyLayoutConfigsLoader::getDefaultConfigForModality(const QString &modality)
{
    if (modality == "CR" || modality == "DX" || modality == "ES" || modality == "MG" || modality == "OP" || modality == "RF" || modality == "US" || modality == "XC")
    {
        
        
        return StudyLayoutConfig(modality, StudyLayoutConfig::UnfoldImages, StudyLayoutConfig::LeftToRightFirst);
    }
    else if (modality == "CT")
    {
        StudyLayoutConfig config(modality, StudyLayoutConfig::UnfoldSeries, StudyLayoutConfig::LeftToRightFirst);
        config.addExclusionCriteria(StudyLayoutConfig::Localizer);
        config.addExclusionCriteria(StudyLayoutConfig::CTAttenuationCorrection);
        return config;
    }
    else if (modality == "MR")
    {
        StudyLayoutConfig config(modality, StudyLayoutConfig::UnfoldSeries, StudyLayoutConfig::LeftToRightFirst);
        config.addExclusionCriteria(StudyLayoutConfig::Survey);
        return config;
    }
    else if (modality == "NM" || modality == "PT" || modality == "SC" || modality == "XA")
    {
        return StudyLayoutConfig(modality, StudyLayoutConfig::UnfoldSeries, StudyLayoutConfig::LeftToRightFirst);
    }
    else
    {
        return StudyLayoutConfig(modality);
    }
}

}
