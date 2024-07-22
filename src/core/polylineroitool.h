// note: reviewed
﻿#ifndef DVIEWPOLYLINEROITOOL_H
#define DVIEWPOLYLINEROITOOL_H

#include "roitool.h"

namespace dview {

class DrawerPolyline;
class DrawerPolygon;

 
                                                                                  
   
class PolylineROITool : public ROITool {
Q_OBJECT
public:
    explicit PolylineROITool(QViewer *viewer, QObject *parent = nullptr);
    ~PolylineROITool() override;

    void handleEvent(long unsigned eventID) override;

protected:
    void setTextPosition(DrawerText *text) override;

private slots:
    
    void initialize();

private:
    
    
    void handlePointAddition();

    
    void annotateNewPoint();

    
    void simulateClosingPolyline();

    
    void closeForm();

    
    void deleteTemporalRepresentation();

    
    QList<QVector<double> > getBoundingBoxPoints();

    
    void equalizeDepth();

private:
    
    QPointer<DrawerPolyline> m_mainPolyline;

    
    
    QPointer<DrawerPolyline> m_closingPolyline;
};

}

#endif
