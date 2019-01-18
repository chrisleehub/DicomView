#ifndef DVIEWSTUDYLAYOUTCONFIGSLOADER_H
#define DVIEWSTUDYLAYOUTCONFIGSLOADER_H

class QString;

namespace dview {

class StudyLayoutConfig;

class StudyLayoutConfigsLoader {
public:
    StudyLayoutConfigsLoader();
    ~StudyLayoutConfigsLoader();

    
    void load();

    
    static StudyLayoutConfig getDefaultConfigForModality(const QString &modality);
};

} 
#endif
