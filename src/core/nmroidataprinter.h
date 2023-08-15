#ifndef DVIEW_NMROIDATAPRINTER_H
#define DVIEW_NMROIDATAPRINTER_H

#include "abstractroidataprinter.h"

namespace dview {

 
                                           
                                                                                                       
 
class NMROIDataPrinter : public AbstractROIDataPrinter
{
public:
    NMROIDataPrinter(const QMap<int, ROIData> &roiDataMap, double areaInMm2, const QString &areaString, Q2DViewer *viewer);
    ~NMROIDataPrinter();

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
