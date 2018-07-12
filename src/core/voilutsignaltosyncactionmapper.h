#ifndef DVIEWVOILUTSIGNALTOSYNCACTIONMAPPER_H
#define DVIEWVOILUTSIGNALTOSYNCACTIONMAPPER_H

#include "signaltosyncactionmapper.h"

namespace dview {

class VoiLut;
class Volume;

 
                                                                                         
  
class VoiLutSignalToSyncActionMapper : public SignalToSyncActionMapper {
Q_OBJECT
public:
    VoiLutSignalToSyncActionMapper(QObject *parent = 0);
    ~VoiLutSignalToSyncActionMapper();

    
    virtual void mapProperty();

protected:
    void mapSignal();
    void unmapSignal();

protected slots:
    
    
    void mapToSyncAction(Volume *volume, const VoiLut &voiLut);

private:
    QList<QMetaObject::Connection> connections;
};

} 

#endif
