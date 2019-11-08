#ifndef DVIEWQCONFIGURATIONDIALOG_H
#define DVIEWQCONFIGURATIONDIALOG_H

#include "ui_qconfigurationdialogbase.h"

#include <QDialog>
#include <QMultiMap>

namespace dview {

 
                                                                   
   
class QConfigurationDialog : public QDialog, private ::Ui::QConfigurationDialogBase {
Q_OBJECT
public:
    QConfigurationDialog(QWidget *parent = 0, Qt::WindowFlags f = 0);

    ~QConfigurationDialog();

protected:
    
    void closeEvent(QCloseEvent* event);

private slots:
    
    
    void setViewAdvancedConfiguration();

    
    void sectionChanged(int index);

private:
    
    enum ConfigurationType { BasicConfiguration, AdvancedConfiguration };

    
    void addConfigurationWidget(QWidget *widget, const QString &name, ConfigurationType type);

private:
    QMultiMap<ConfigurationType, QListWidgetItem*> m_configurationListItems;
    QList<QWidget*> m_configurationScreenWidgets;
};

}

#endif
