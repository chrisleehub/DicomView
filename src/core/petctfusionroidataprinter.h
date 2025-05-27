// note: reviewed
﻿#ifndef DVIEWPETCTFUSIONROIDATAPRINTER_H
#define DVIEWPETCTFUSIONROIDATAPRINTER_H

#include "abstractroidataprinter.h"

namespace dview {

class Q2DViewer;

 
                                             
                                                  
                                                                                                                        
  
class PETCTFusionROIDataPrinter : public AbstractROIDataPrinter {
public:
    PETCTFusionROIDataPrinter(const QMap<int, ROIData> &roiDataMap, const QString &areaString, Q2DViewer *viewer);
    ~PETCTFusionROIDataPrinter();

    virtual QString getString();

protected:
    virtual void gatherData();
};

} 

#endif
