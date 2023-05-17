#ifndef DVIEW_NMCTFUSIONROIDATAPRINTER_H
#define DVIEW_NMCTFUSIONROIDATAPRINTER_H

#include "abstractroidataprinter.h"

namespace dview {

 
                                            
                                                 
                                                                                            
 
class NMCTFusionROIDataPrinter : public AbstractROIDataPrinter
{
public:
    NMCTFusionROIDataPrinter(const QMap<int, ROIData> &roiDataMap, double areaInMm2, const QString &areaString, Q2DViewer *viewer);
    virtual ~NMCTFusionROIDataPrinter();

protected:
    virtual void gatherData();
    virtual QString getFormattedDataString() const;

private:
    
    QString m_maxString;
    QString m_sumString;
    QString m_countsPerMm2String;
    double m_areaInMm2;
};

} 

#endif 
