#ifndef DVIEWSTUDYLAYOUTCONFIGSETTINGSMANAGER_H
#define DVIEWSTUDYLAYOUTCONFIGSETTINGSMANAGER_H

#include <QList>

namespace dview {

class StudyLayoutConfig;

  
                                                                                                             
   
class StudyLayoutConfigSettingsManager {
public:
    StudyLayoutConfigSettingsManager();
    ~StudyLayoutConfigSettingsManager();

    
    QList<StudyLayoutConfig> getConfigList() const;

    

    
    bool addItem(const StudyLayoutConfig &config);

    
    bool updateItem(const StudyLayoutConfig &config);

    
    bool deleteItem(const StudyLayoutConfig &config);
};

}

#endif
