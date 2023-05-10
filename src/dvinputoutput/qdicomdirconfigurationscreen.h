#ifndef DVIEWQDICOMDIRCONFIGURATIONSCREEN_H
#define DVIEWQDICOMDIRCONFIGURATIONSCREEN_H

#include "ui_qdicomdirconfigurationscreenbase.h"

namespace dview {

class Status;

 
                                                                          
   
class QDICOMDIRConfigurationScreen : public QWidget, private Ui::QDICOMDIRConfigurationScreenBase {
Q_OBJECT

public:
    
    QDICOMDIRConfigurationScreen(QWidget *parent = 0);

    
    ~QDICOMDIRConfigurationScreen();

private:
    
    void createConnections();
    
    
    void setupSettingsUpdatesConnections();

    
    void loadDICOMDIRDefaults();

    
    void enableCopyFolderContentPathWidgets(bool enable);
    
    
    void updateCopyFolderContentPathOptions();

    
    
    
    bool validateBurningApplicationPath(const QString &path);
    
    
    bool validateCopyFolderContentPath(const QString &path);

private slots:
    
    void examinateDICOMDIRBurningApplicationPath();

    
    void examinateDICOMDIRFolderPathToCopy();

    
    void updateExplicitLittleEndianSetting(bool enable);
    void checkAndUpdateBurningApplicationPathSetting(const QString &text);
    void updateBurningApplicationParametersSetting();
    void updateDifferentCDDVDParametersSetting(bool enable);
    void updateBurningApplicationCDParametersSetting();
    void updateBurningApplicationDVDParametersSetting();
    void checkAndUpdateCopyFolderContentPathSetting(const QString &text);
    void updateCopyContentsFromUSBOrHardDiskSetting(bool enable);
    void updateCopyContentsFromCDOrDVDSetting(bool enable);
};

};

#endif
