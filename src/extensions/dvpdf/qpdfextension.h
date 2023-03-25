#ifndef DVIEW_QPDFEXTENSION_H
#define DVIEW_QPDFEXTENSION_H

#include <QWidget>
#include "ui_qpdfextensionbase.h"

namespace dview {

class Patient;

 
                                                                                                                                   
  
class QPdfExtension : public QWidget, private ::Ui::QPdfExtensionBase {

    Q_OBJECT

public:

    explicit QPdfExtension(QWidget *parent = 0);
    virtual ~QPdfExtension();

    
    void setPatient(Patient *patient);

protected:
    virtual void showEvent(QShowEvent *event) override;

private slots:

    
    void openPdf(QListWidgetItem *item);

};

} 

#endif 
