#ifndef DVIEWGENERICDISTANCETOOL_H
#define DVIEWGENERICDISTANCETOOL_H

#include "measurementtool.h"

#include <QPointer>

namespace dview {

class DrawerLine;
class DrawerText;

 
                                                          
  
class GenericDistanceTool : public MeasurementTool {
Q_OBJECT
public:
    explicit GenericDistanceTool(QViewer *viewer, QObject *parent = nullptr);
    ~GenericDistanceTool() override;

    void handleEvent(long unsigned eventID) override;

protected:
    
    virtual void handleLeftButtonPress() = 0;
    virtual void handleMouseMove() = 0;
    
    virtual void abortDrawing() = 0;

    
    void handleKeyPress();
    
    MeasureComputer* getMeasureComputer() const override;
    
    
    void drawMeasurement();
    
    
    void placeMeasurementText(DrawerText *text);

protected:
    
    QPointer<DrawerLine> m_distanceLine;
};

} 

#endif
