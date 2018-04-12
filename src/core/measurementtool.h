#ifndef DVIEWMEASUREMENTTOOL_H
#define DVIEWMEASUREMENTTOOL_H

#include "tool.h"

#include "measurementmanager.h"

namespace dview {

class QViewer;
class Q2DViewer;
class Image;
class MeasureComputer;

 
                                         
  
class MeasurementTool : public Tool {
Q_OBJECT
public:
    explicit MeasurementTool(QViewer *viewer, QObject *parent = nullptr);
    ~MeasurementTool() override;

protected:
    
    virtual MeasureComputer* getMeasureComputer() const = 0;
    
    
    QString getMeasurementString();

    
    double getMeasurement() const;

    
    MeasurementManager::MeasurementUnitsType getMeasurementUnits() const;
    
private:
    
    Image* getImageForMeasurement() const;

protected:
    
    Q2DViewer *m_2DViewer;
};

} 

#endif
