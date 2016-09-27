#ifndef DVIEWSYNCHRONIZETOOL_H
#define DVIEWSYNCHRONIZETOOL_H

#include "tool.h"

namespace dview {

class Q2DViewer;
class SynchronizeToolData;

 
                                                
   
class SynchronizeTool : public Tool {
Q_OBJECT
public:
    explicit SynchronizeTool(QViewer *viewer, QObject *parent = nullptr);
    ~SynchronizeTool() override;

    void handleEvent(unsigned long eventID) override;

    
    void setToolData(ToolData *data) override;

    
    ToolData* getToolData() const override;

    
    
    
    
    void setEnabled(bool enabled);

private slots:
    
    void setIncrement(int slice);

    
    void applySliceChanges();

    
    
    void reset();

private:
    
    int m_lastSlice;

    
    QString m_lastView;

    
    double m_roundLostSpacingBetweenSlices;

    
    SynchronizeToolData *m_toolData;

    
    Q2DViewer *m_q2dviewer;

    
    bool m_enabled;
};

}

#endif
