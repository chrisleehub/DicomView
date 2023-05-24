#ifndef DVIEWROIDATAPRINTER_H
#define DVIEWROIDATAPRINTER_H

#include "abstractroidataprinter.h"

namespace dview {

class Q2DViewer;

 
                                   
                                                                      
  
class ROIDataPrinter : public AbstractROIDataPrinter {
public:
    ROIDataPrinter(const QMap<int, ROIData> &roiDataMap, const QString &areaString, Q2DViewer *viewer);
    ~ROIDataPrinter();

protected:
    virtual void gatherData();
};

} 

#endif
