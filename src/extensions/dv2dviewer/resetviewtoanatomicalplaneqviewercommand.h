// note: reviewed
﻿#ifndef DVIEW_RESETVIEWTOANATOMICALPLANEQVIEWERCOMMAND_H
#define DVIEW_RESETVIEWTOANATOMICALPLANEQVIEWERCOMMAND_H

#include "qviewercommand.h"

#include "anatomicalplane.h"

namespace dview {

class Q2DViewer;

 
                                                                                                                                       
  
class ResetViewToAnatomicalPlaneQViewerCommand : public QViewerCommand
{
    Q_OBJECT

public:
    ResetViewToAnatomicalPlaneQViewerCommand(Q2DViewer *viewer, const AnatomicalPlane &anatomicalPlane, QObject *parent = 0);
    virtual ~ResetViewToAnatomicalPlaneQViewerCommand();

public slots:
    virtual void execute();

private:
    Q2DViewer *m_viewer;
    AnatomicalPlane m_anatomicalPlane;

};

} 

#endif 
