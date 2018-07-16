#ifndef DVIEWSTUDYLAYOUTCONFIGSETTINGSCONVERTER_H
#define DVIEWSTUDYLAYOUTCONFIGSETTINGSCONVERTER_H

#include "settings.h"
#include "studylayoutconfig.h"

namespace dview {

  
                                                                                                                                       
   
class StudyLayoutConfigSettingsConverter {
public:
    StudyLayoutConfigSettingsConverter();
    ~StudyLayoutConfigSettingsConverter();

    
    StudyLayoutConfig fromSettingsListItem(const Settings::SettingsListItemType &item) const;

    
    Settings::SettingsListItemType toSettingsListItem(const StudyLayoutConfig &config) const;

private:
    
    static const QString ModalityKey;
    static const QString MaxNumberOfViewersKey;
    static const QString ExclusionCriteriaKey;
    static const QString UnfoldByKey;
    static const QString UnfoldDirectionKey;
    
    static const QString StringListSeparator;

    
    static const QString Survey;
    static const QString Localizer;
    static const QString CTAttenuationCorrection;
    static const QString LeftToRight;
    static const QString TopToBottom;
    static const QString Images;
    static const QString Series;

private:
    
    QString getAsSettingsStringValue(const StudyLayoutConfig::ExclusionCriteriaType &criteria) const;
    QString getAsSettingsStringValue(const StudyLayoutConfig::UnfoldDirectionType &direction) const;
    QString getAsSettingsStringValue(const StudyLayoutConfig::UnfoldType &unfoldBy) const;
    
    
    QList<StudyLayoutConfig::ExclusionCriteriaType> getExclusionCriteriaFromSettingsValue(const QString &value) const;
    StudyLayoutConfig::UnfoldDirectionType getUnfoldDirectionFromSettingsValue(const QString &value) const;
    StudyLayoutConfig::UnfoldType getUnfoldTypeFromSettingsValue(const QString &value) const;
};

}

#endif
