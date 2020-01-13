#ifndef QEXTERNALAPPLICATIONCONFIGURATIONSCREEN_H
#define QEXTERNALAPPLICATIONCONFIGURATIONSCREEN_H

#include "ui_qexternalapplicationconfigurationscreenbase.h"

#include <QList>

namespace dview {

class ExternalApplication;

 
                                                 

                                                                          
                                                      
  
class QExternalApplicationConfigurationScreen : public QWidget, private Ui::QExternalApplicationConfigurationScreenBase {
Q_OBJECT
public:
    
    
    
    explicit QExternalApplicationConfigurationScreen(QWidget *parent = 0);
    ~QExternalApplicationConfigurationScreen();

    
    
    void setExternalApplications(const QList<ExternalApplication> &externalApplications);
    
    
    
    QList<ExternalApplication> getExternalApplications() const;

    
    
    void addApplication(const ExternalApplication &externalApplication);

protected:
    
    
    
    void closeEvent(QCloseEvent *event);

private:

    
    
    void moveItem(int shift = -1);

    
    
    
    
    
    void checkGrayeds();

private slots:
    void addCommandClicked();
    void buttonAddUrlClicked();
    void buttonDeleteClicked();
    void buttonDownClicked();
    void buttonUpClicked();
    void tableCurrentItemChanged(QTableWidgetItem* current, QTableWidgetItem* previous);

};

} 

#endif
