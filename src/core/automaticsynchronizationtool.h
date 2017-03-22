#ifndef DVIEWAUTOMATICSYNCHRONIZATIONTOOL_H
#define DVIEWAUTOMATICSYNCHRONIZATIONTOOL_H

#include "tool.h"

namespace dview {

class Q2DViewer;
class AutomaticSynchronizationToolData;
class ImagePlane;
class SliceLocator;

 
                                                           
 
class AutomaticSynchronizationTool : public Tool {
Q_OBJECT
public:
    
    explicit AutomaticSynchronizationTool(QViewer *viewer, QObject *parent = nullptr);
    ~AutomaticSynchronizationTool() override;

    
    void handleEvent(unsigned long eventID) override;

    
    virtual void setToolData(ToolData *data) override;

    
    virtual ToolData* getToolData() const override;

    
    void connectToViewer();
    
    void disconnectFromViewer();

    
    
    bool getSynchronizedSlice(int &slice);

public slots:
    
    void changePositionIfActive();

private slots:
    
    void updatePosition();

    
    void reset();

private:
    
    void setPositionToToolData();

    
    void initialize();

    
    void updateSliceLocator();

private:
    
    AutomaticSynchronizationToolData *m_toolData;

    
    Q2DViewer *m_2DViewer;

    
    SliceLocator *m_sliceLocator;
};

}

#endif
