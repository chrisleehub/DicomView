#ifndef DVIEWPAIREDVOLUMEDISPLAYUNITHANDLER_H
#define DVIEWPAIREDVOLUMEDISPLAYUNITHANDLER_H

#include "genericvolumedisplayunithandler.h"

namespace dview {

 
                                                   
                                         
 
class PairedVolumeDisplayUnitHandler : public GenericVolumeDisplayUnitHandler {

    Q_OBJECT

public:
    PairedVolumeDisplayUnitHandler(QObject *parent = nullptr);
    virtual ~PairedVolumeDisplayUnitHandler();

    virtual int getMaximumNumberOfInputs() const;
};

} 

#endif
