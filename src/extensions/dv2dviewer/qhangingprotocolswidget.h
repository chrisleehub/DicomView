#ifndef DVIEWMENUGRIDWIDGET_H
#define DVIEWMENUGRIDWIDGET_H

#include <QWidget>
#include "ui_qhangingprotocolswidgetbase.h"

namespace dview {

class HangingProtocol;

 
                                                                                                                                                                
                                                                                                                               
  
class QHangingProtocolsWidget : public QWidget, private ::Ui::QHangingProtocolsWidgetBase {
Q_OBJECT
public:
    explicit QHangingProtocolsWidget(QWidget *parent = 0);
    virtual ~QHangingProtocolsWidget();

public slots:
    
    void setItems(const QList<HangingProtocol*> &combined, const QList<HangingProtocol*> &current, const QList<HangingProtocol*> &prior);
    
    void setHangingItems(const QList<HangingProtocol*> &listOfCandidates);

    
    
    void setActiveCombinedHangingProtocol(HangingProtocol *HangingProtocol);
    
    
    void setActiveCurrentHangingProtocol(HangingProtocol *hangingProtocol);
    
    
    void setActivePriorHangingProtocol(HangingProtocol *hangingProtocol);

signals:
    
    void selectedCombined(int);
    
    void selectedCurrent(int);
    
    void selectedPrior(int);
    
    void selectedGrid(int);

};

}

#endif
