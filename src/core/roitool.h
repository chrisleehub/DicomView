#ifndef DVIEWROITOOL_H
#define DVIEWROITOOL_H

#include "measurementtool.h"
#include "volume.h"
#include "line3d.h"
#include <QPointer>

namespace dview {

class DrawerPolygon;
class DrawerText;
class ROIData;
class AbstractROIDataPrinter;
class SliceOrientedVolumePixelData;

 
                                                               
                                                                   
                                                                                        
                                                                                      
                                                                                              
   
class ROITool : public MeasurementTool {
Q_OBJECT
public:
    explicit ROITool(QViewer *viewer, QObject *parent = nullptr);
    ~ROITool() override;

protected:
    MeasureComputer* getMeasureComputer() const override;
    
    
    void printData();

    
    QString getAnnotation();
    
    virtual void setTextPosition(DrawerText *text);

protected:
    
    QPointer<DrawerPolygon> m_roiPolygon;

private:
    
    
    QMap<int, ROIData> computeROIData();
    
    
    
    ROIData computeVoxelValues(const QList<Line3D> &polygonSegments, Point3D sweepLineBeginPoint, Point3D sweepLineEndPoint, double sweepLineEnd, int inputNumber);
    
    
    
    QList<int> getIndexOfSegmentsCrossingAtHeight(const QList<Line3D> &segments, double height, int heightIndex);

    
    QList<double*> getIntersectionPoints(const QList<Line3D> &polygonSegments, const Line3D &sweepLine, const OrthogonalPlane &view);

    
    void addVoxelsFromIntersections(const QList<double*> &intersectionPoints, const OrthogonalPlane &view, SliceOrientedVolumePixelData &pixelData, ROIData &roiData);

    
    AbstractROIDataPrinter* getROIDataPrinter(const QMap<int, ROIData> &roiDataMap);
};

}

#endif
