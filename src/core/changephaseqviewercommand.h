#ifndef DVIEWCHANGEPHASEQVIEWERCOMMAND_H
#define DVIEWCHANGEPHASEQVIEWERCOMMAND_H

#include "qviewercommand.h"

namespace dview {

class Q2DViewer;

 
                                                                 
   
class ChangePhaseQViewerCommand : public QViewerCommand {
Q_OBJECT
public:
    enum PhasePosition { MinimumPhase, MiddlePhase, MaximumPhase, CustomPhase };

    
    ChangePhaseQViewerCommand(Q2DViewer *viewer, PhasePosition phase, QObject *parent = 0);

    
    
    ChangePhaseQViewerCommand(Q2DViewer *viewer, int phase, QObject *parent = 0);

public slots:
    void execute();

private:
    Q2DViewer *m_viewer;
    PhasePosition m_phasePosition;
    int m_customPhaseNumber;
};

}

#endif 
