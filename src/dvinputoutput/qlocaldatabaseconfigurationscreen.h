#ifndef DVIEWQLOCALDATABASECONFIGURATIONSCREEN_H
#define DVIEWQLOCALDATABASECONFIGURATIONSCREEN_H

#include "ui_qlocaldatabaseconfigurationscreenbase.h"

namespace dview {

 
                                                                           
   
class QLocalDatabaseConfigurationScreen : public QWidget, private Ui::QLocalDatabaseConfigurationScreenBase {
Q_OBJECT

public:
    
    QLocalDatabaseConfigurationScreen(QWidget *parent = 0);

    
    ~QLocalDatabaseConfigurationScreen();

private slots:
    
    void examinateDataBaseRoot();

    
    void examinateCacheImagePath();

    
    void deleteStudies();

    
    void clearCache();

    
    void compactCache();

    
    void checkAndUpdateDatabasePathSetting(const QString &text);
    void checkAndUpdateCachePathSetting(const QString &text);
    void updateMinimumSpaceRequiredSetting(const QString &text);
    void updateDeleteOldStudiesSetting(bool enable);
    void updateMaximumDaysNotViewedSetting(const QString &text);
    void updateDeleteStudiesWhenNoFreeSpaceSetting(bool enable);
    void updateDiskSpaceToFreeSetting(const QString &text);

private:
    
    void createConnections();

    
    void configureInputValidator();

    
    void loadCacheDefaults();

    
    bool validateDatabaseApplicationPath(const QString &text);
    bool validateDICOMFilesCachePath(const QString &text);

    
    void cacheImagePathEditingFinish();
private:
};

};

#endif
