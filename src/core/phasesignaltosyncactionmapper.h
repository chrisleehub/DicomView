#ifndef PHASESIGNALTOSYNCACTIONMAPPER_H
#define PHASESIGNALTOSYNCACTIONMAPPER_H

#include "signaltosyncactionmapper.h"

namespace dview {

 
                                                                                       
  
class PhaseSignalToSyncActionMapper : public SignalToSyncActionMapper {

    Q_OBJECT

public:
    PhaseSignalToSyncActionMapper(QObject *parent = 0);
    virtual ~PhaseSignalToSyncActionMapper();

    
    virtual void mapProperty();

protected:
    
    virtual void mapSignal();

    
    virtual void unmapSignal();

private slots:
    
    void mapToSyncAction(int phase);

};

}

#endif
