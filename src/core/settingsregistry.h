#ifndef DVIEWSETTINGSREGISTRY_H
#define DVIEWSETTINGSREGISTRY_H

#include "singleton.h"
#include "settings.h"
#include <QMap>
#include <QVariant>
#include <QPair>

namespace dview {

class SettingsRegistry : public Singleton<SettingsRegistry> {
public:
    
    void addSetting(const QString &key, const QVariant &defaultValue, Settings::Properties properties = Settings::None);

    
    QVariant getDefaultValue(const QString &key);

    
    
    
    Settings::AccessLevel getAccessLevel(const QString &key) const;

    
    Settings::Properties getProperties(const QString &key);

protected:
    
    
    friend class Singleton<SettingsRegistry>;
    SettingsRegistry();
    ~SettingsRegistry();

private:
    
    void loadAccesLevelTable();

private:
    
    
    
    QMap<QString, QPair<QVariant, Settings::Properties> > m_keyDefaultValueAndPropertiesMap;

    
    QMap<QString, Settings::AccessLevel> m_accessLevelTable;

};

} 

#endif
