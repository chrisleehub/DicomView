#ifndef DVIEW_QLICENSEDIALOG_H
#define DVIEW_QLICENSEDIALOG_H

#include <QDialog>
#include "ui_qlicensedialogbase.h"

namespace dview {

 
                                                                                                
  
class QLicenseDialog : public QDialog, private ::Ui::QLicenseDialogBase
{
    Q_OBJECT

public:
    explicit QLicenseDialog(QWidget *parent = 0);

};


} 

#endif 
