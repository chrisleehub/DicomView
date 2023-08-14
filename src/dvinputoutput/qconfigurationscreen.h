#ifndef DVIEWQCONFIGURATIONSCREEN_H
#define DVIEWQCONFIGURATIONSCREEN_H

#include "ui_qconfigurationscreenbase.h"

namespace dview {

class PacsDevice;

 
                                                            
   
class QConfigurationScreen : public QWidget, private Ui::QConfigurationScreenBase {
Q_OBJECT
public:
    
    QConfigurationScreen(QWidget *parent = 0);

    
    ~QConfigurationScreen();

private slots:
    
    void clear();

    
    void addPacs();

    
    void updateSelectedPACSInformation();

    
    void updatePacs();

    
    void deletePacs();

    
    void test();

    
    
    void checkIncomingConnectionsPortNotInUse();

    
    void queryRetrieveServiceEnabledChanged();

    
    void storeServiceEnabledChanged();

    
    
    void onQueryRetrieveServicePortChanged();

    
    void updateAETitleSetting();
    void updateTimeoutSetting();
    void updateLocalPortSetting();
    void updateMaxConnectionsSetting();
    
    
    void updateInstitutionNameSetting();
    void updateInstitutionAddressSetting();
    void updateInstitutionTownSetting();
    void updateInstitutionZipCodeSetting();
    void updateInstitutionCountrySetting();
    void updateInstitutionEmailSetting();
    void updateInstitutionPhoneNumberSetting();

private:
    
    void createConnections();
    void createLocalConfigurationTabConnections();

    
    void configureInputValidator();

    
    
    bool validatePacsDeviceToEcho();

    
    bool validatePacsDeviceToSave();

    
    void fillPacsListView();

    
    void loadPacsDefaults();

    
    void loadInstitutionInformation();

    
    bool isIncomingConnectionsPortInUseByAnotherApplication();

    
    PacsDevice getPacsDeviceFromControls();

private:
    
    QString m_selectedPacsID;
};

};

#endif
