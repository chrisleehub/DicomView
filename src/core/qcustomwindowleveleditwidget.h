#ifndef DVIEWQCUSTOMWINDOWLEVELEDITWIDGET_H
#define DVIEWQCUSTOMWINDOWLEVELEDITWIDGET_H

#include "ui_qcustomwindowleveleditwidgetbase.h"

#include "windowlevel.h"

namespace dview {




class QCustomWindowLevelEditWidget : public QDialog, private Ui::QCustomWindowLevelEditWidgetBase {
Q_OBJECT
public:
    QCustomWindowLevelEditWidget(QWidget *parent = 0);
    ~QCustomWindowLevelEditWidget();

    
    void setDefaultWindowLevel(const WindowLevel &windowLevel);

private:
    
    void createConnections();

    
    void loadCustomWindowLevelPresets();

    
    bool validate() const;

    
    QTreeWidgetItem* addWindowLevelItem(const WindowLevel &windowLevel);

private slots:
    
    void addNewWindowLevel();

    
    void removeWindowLevel();

    
    void updatePresetsIfAreValid();

private:
    
    WindowLevel m_defaultWindowLevel;
};

}

#endif
