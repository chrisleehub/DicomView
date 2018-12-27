#ifndef DVIEWQLAYOUTOPTIONSWIDGET_H
#define DVIEWQLAYOUTOPTIONSWIDGET_H

#include "ui_qlayoutoptionswidgetbase.h"

namespace dview {

class StudyLayoutConfig;

 
                                                                  
                                                               
  
class QLayoutOptionsWidget : public QWidget, private Ui::QLayoutOptionsWidgetBase {
Q_OBJECT
public:
    QLayoutOptionsWidget(const QString &modality, QWidget *parent = 0);
    ~QLayoutOptionsWidget();

private:
    
    void initialize();

    
    void populateMaxViewersComboBox();

    
    void setupConnections();

    void setStudyLayoutConfig(const StudyLayoutConfig &config);

    
    void updateDisplayedSettings();

private slots:
    
    void updateAutomaticLayoutSettings();

    
    void restoreAutomaticLayoutSettingsDefaults();

    
    void updateHangingProtocolSetting(bool enable);

private:
    
    QString m_modality;
};

} 

#endif
