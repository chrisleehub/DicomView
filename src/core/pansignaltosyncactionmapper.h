#ifndef DVIEWPANSIGNALTOSYNCACTIONMAPPER_H
#define DVIEWPANSIGNALTOSYNCACTIONMAPPER_H

#include "signaltosyncactionmapper.h"

namespace dview {

 
                                                                                            
  
class PanSignalToSyncActionMapper : public SignalToSyncActionMapper {
Q_OBJECT
public:
    PanSignalToSyncActionMapper(QObject *parent = 0);
    ~PanSignalToSyncActionMapper();

    
    virtual void mapProperty();

protected:
    void mapSignal();
    void unmapSignal();

protected slots:
    
    
    void mapToSyncAction(double *vector);
};

} 

#endif
