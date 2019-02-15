#ifndef DVIEWRENDERQVIEWERCOMMAND_H
#define DVIEWRENDERQVIEWERCOMMAND_H

#include "qviewercommand.h"

namespace dview {

class Q2DViewer;

 
                                                            
   
class RenderQViewerCommand : public QViewerCommand {
Q_OBJECT
public:
    RenderQViewerCommand(Q2DViewer *viewer, QObject *parent = 0);

public slots:
    void execute();

private:
    Q2DViewer *m_viewer;
};

}

#endif 
