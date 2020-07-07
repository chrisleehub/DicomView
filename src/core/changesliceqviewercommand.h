#ifndef DVIEWCHANGESLICEQVIEWERCOMMAND_H
#define DVIEWCHANGESLICEQVIEWERCOMMAND_H

#include "qviewercommand.h"

namespace dview {

class Q2DViewer;

 
                                                                   
   
class ChangeSliceQViewerCommand : public QViewerCommand {
Q_OBJECT
public:
    enum SlicePosition { MinimumSlice, MiddleSlice, MaximumSlice, CustomSlice };

    
    ChangeSliceQViewerCommand(Q2DViewer *viewer, SlicePosition slice, QObject *parent = 0);

    
    
    ChangeSliceQViewerCommand(Q2DViewer *viewer, int slice, QObject *parent = 0);

public slots:
    void execute();

private:
    Q2DViewer *m_viewer;
    SlicePosition m_slicePosition;
    int m_customSliceNumber;
};

}

#endif 
