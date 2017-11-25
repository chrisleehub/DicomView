#ifndef DVIEWQPACSLIST_H
#define DVIEWQPACSLIST_H

#include "ui_qpacslistbase.h"
#include <QWidget>
#include <QList>
#include "pacsdevicemanager.h"

namespace dview {

class Status;
class PacsDevice;

 
                                                                                                                             
   
class QPacsList : public QWidget, private Ui::QPacsListBase {
Q_OBJECT
public:
    
    QPacsList(QWidget *parent = 0);

    
    QList<PacsDevice> getSelectedPacs();

    
    void clearSelection();

    
    ~QPacsList();

    
    void setFilterPACSByService(PacsDeviceManager::FilterPACSByService);
    PacsDeviceManager::FilterPACSByService getFilterPACSByService();

    
    void setShowQueryPacsDefaultHighlighted(bool showHighlighted);
    bool getShowQueryPacsDefaultHighlighted();

public slots:
    
    void refresh();

signals:
    
    void pacsSelectionChanged();

private slots:
    
    
    void setDefaultPACS(QTreeWidgetItem *item);

private:
    PacsDeviceManager::FilterPACSByService m_filterPacsByService;
    bool m_showQueryPacsDefaultHighlighted;
};

};

#endif
