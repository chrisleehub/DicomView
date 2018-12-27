#ifndef DVIEWIMAGEORIENTATIONSIGNALTOSYNCACTIONMAPPER_H
#define DVIEWIMAGEORIENTATIONSIGNALTOSYNCACTIONMAPPER_H

#include "signaltosyncactionmapper.h"

namespace dview {

class PatientOrientation;

 
                                                                                                               
  
class ImageOrientationSignalToSyncActionMapper : public SignalToSyncActionMapper {
Q_OBJECT
public:
    ImageOrientationSignalToSyncActionMapper(QObject *parent = 0);
    ~ImageOrientationSignalToSyncActionMapper();

    
    virtual void mapProperty();

protected:
    void mapSignal();
    void unmapSignal();

protected slots:
    
    
    void mapToSyncAction(const PatientOrientation &orientation);
};

} 

#endif
