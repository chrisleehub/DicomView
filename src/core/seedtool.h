#ifndef DVIEWSEEDTOOL_H
#define DVIEWSEEDTOOL_H

#include "tool.h"

namespace dview {

class Q2DViewer;
class SeedToolData;

 
                                                     
   
class SeedTool : public Tool {
Q_OBJECT
public:
    
    enum { None, Seeding };

    explicit SeedTool(QViewer *viewer, QObject *parent = nullptr);
    ~SeedTool() override;

    void handleEvent(long unsigned eventID) override;

    
    ToolData* getToolData() const override;

    
    void setToolData(ToolData *data) override;

    
    void setSeed(QVector<double> seedPosition, int slice);

signals:
    void seedChanged(double, double, double);

private:
    
    void setSeed();

    
    void doSeeding();

    
    void endSeeding();

    
    void updateSeedPosition();

private:
    
    Q2DViewer *m_2DViewer;

    
    int m_state;

    
    SeedToolData *m_myData;

    
    bool m_drawn;

};

}

#endif
