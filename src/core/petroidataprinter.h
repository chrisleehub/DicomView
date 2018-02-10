#ifndef DVIEWPETROIDATAPRINTER_H
#define DVIEWPETROIDATAPRINTER_H

#include "abstractroidataprinter.h"

namespace dview {

class Q2DViewer;

 
                                  
  
class PETROIDataPrinter : public AbstractROIDataPrinter {
public:
    PETROIDataPrinter(const QMap<int, ROIData> &roiDataMap, const QString &areaString, Q2DViewer *viewer);
    ~PETROIDataPrinter();

    virtual QString getString();

protected:
    virtual void gatherData();
};

} 

#endif
