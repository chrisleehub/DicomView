#ifndef DVIEWSINGLEVOLUMEDISPLAYUNITHANDLER_H
#define DVIEWSINGLEVOLUMEDISPLAYUNITHANDLER_H

#include "genericvolumedisplayunithandler.h"

namespace dview {

 
                                                       
                                         
 
class SingleVolumeDisplayUnitHandler : public GenericVolumeDisplayUnitHandler {

    Q_OBJECT

public:
    SingleVolumeDisplayUnitHandler(QObject *parent = nullptr);
    virtual ~SingleVolumeDisplayUnitHandler();

    virtual int getMaximumNumberOfInputs() const;

};

} 

#endif
