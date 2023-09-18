#ifndef DVIEWABSTRACTROIDATAPRINTER_H
#define DVIEWABSTRACTROIDATAPRINTER_H

#include <QMap>
#include <QString>

namespace dview {

class ROIData;
class Q2DViewer;
class Image;

 
                                                                                                                                   
    
                                                                                                                                   
                                                                      
  
class AbstractROIDataPrinter {
public:
    AbstractROIDataPrinter(const QMap<int, ROIData> &roiDataMap, const QString &areaString, Q2DViewer *viewer);
    virtual ~AbstractROIDataPrinter();

    
    QString getString();

protected:
    
    
    virtual void gatherData() = 0;

    
    
    virtual QString getFormattedDataString() const;
    
    
    
    QString getStandardizedUptakeValueMeasureString(ROIData &roiData, Image *petImage) const;

    
    QString getFormattedValueString(double value, const QString &units) const;

    
    
    Image* getCurrentImage(Q2DViewer *viewer, int inputIndex) const;

protected:
    
    Q2DViewer *m_2DViewer;
    
    
    QMap<int, ROIData> m_roiDataMap;

    
    QString m_areaString;

    
    QString m_meanString;
    QString m_standardDeviationString;
    QString m_suvString;
};

} 

#endif
