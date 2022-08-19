#ifndef DVIEWZOOMFACTORSIGNALTOSYNCACTIONMAPPER_H
#define DVIEWZOOMFACTORSIGNALTOSYNCACTIONMAPPER_H

#include "signaltosyncactionmapper.h"

#include <QPoint>

namespace dview {

 
                                                                                                 
  
class ZoomFactorSignalToSyncActionMapper : public SignalToSyncActionMapper {
Q_OBJECT
public:
    ZoomFactorSignalToSyncActionMapper(QObject *parent = 0);
    ~ZoomFactorSignalToSyncActionMapper();

    
    virtual void mapProperty();

protected:
    void mapSignal();
    void unmapSignal();

protected slots:
    
    
    void mapToSyncAction(double factor, QPoint zoomCenter);
};

} 

#endif
