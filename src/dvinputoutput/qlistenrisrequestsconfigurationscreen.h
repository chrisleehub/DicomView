#ifndef DVIEWQLISTENRISREQUESTSCONFIGURATIONSCREEN_H
#define DVIEWQLISTENRISREQUESTSCONFIGURATIONSCREEN_H

#include "ui_qlistenrisrequestsconfigurationscreenbase.h"

namespace dview {

 
                               
   
class QListenRisRequestsConfigurationScreen : public QWidget, private Ui::QListenRisRequestsConfigurationScreenBase {
Q_OBJECT

public:
    
    QListenRisRequestsConfigurationScreen(QWidget *parent = 0);

    
    ~QListenRisRequestsConfigurationScreen();

private:
    
    void createConnections();

    
    void loadRisConfiguration();

    
    void configureInputValidator();

private slots:
    
    void updateRISRequestsPortWarning();
    
    
    void updateListenRISRequestsSetting(bool enable);
    void updateRISRequestsPortSetting();
    void updateAutomaticallyViewStudiesSetting(bool enable);
};

};

#endif
