#ifndef DVIEW_SETTINGSACCESSLEVELFILEREADER_H
#define DVIEW_SETTINGSACCESSLEVELFILEREADER_H

#include "settings.h"

namespace dview {

 
                                                                       
                                        
   
class SettingsAccessLevelFileReader {
public:
    SettingsAccessLevelFileReader();
    ~SettingsAccessLevelFileReader();

    
    bool read(const QString &filePath);

    
    QMap<QString, Settings::AccessLevel> getAccessLevelTable() const;

private:
    
    QMap<QString, Settings::AccessLevel> m_accessLevelTable;
};

} 

#endif
