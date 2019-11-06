#ifndef DVIEWAPPLYHANGINGPROTOCOLQVIEWERCOMMAND_H
#define DVIEWAPPLYHANGINGPROTOCOLQVIEWERCOMMAND_H

#include "qviewercommand.h"

namespace dview {

class Q2DViewerWidget;
class Q2DViewer;
class HangingProtocolDisplaySet;

 
                                                                                                                
   

class ApplyHangingProtocolQViewerCommand : public QViewerCommand {
Q_OBJECT
public:
    ApplyHangingProtocolQViewerCommand(Q2DViewerWidget *viewer, HangingProtocolDisplaySet *displaySet, QObject *parent = 0);

public slots:
    void execute();

private:
    
    void applyDisplayTransformations(Q2DViewer *viewer, HangingProtocolDisplaySet *displaySet);

private:
    HangingProtocolDisplaySet *m_displaySet;
    Q2DViewerWidget *m_viewerWidget;
};

} 

#endif 
