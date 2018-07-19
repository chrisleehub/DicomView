#ifndef UDG_QMEDICALDEVICEINFORMATIONDIALOG_H
#define UDG_QMEDICALDEVICEINFORMATIONDIALOG_H

#include "ui_qmedicaldeviceinformationdialogbase.h"

namespace dview {

 
                                                                                                                                                         
  
class QMedicalDeviceInformationDialog : public QDialog, private ::Ui::QMedicalDeviceInformationDialogBase
{
    Q_OBJECT

public:
    explicit QMedicalDeviceInformationDialog(QWidget *parent = nullptr);
    ~QMedicalDeviceInformationDialog();

};

} 

#endif 
