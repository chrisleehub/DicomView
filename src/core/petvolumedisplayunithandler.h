#ifndef PETVOLUMEDISPLAYUNITHANDLER_H
#define PETVOLUMEDISPLAYUNITHANDLER_H

#include "singlevolumedisplayunithandler.h"

namespace dview {

 
                                                           
 
class PETVolumeDisplayUnitHandler : public SingleVolumeDisplayUnitHandler {

    Q_OBJECT

public:
    PETVolumeDisplayUnitHandler(QObject *parent = nullptr);
    virtual ~PETVolumeDisplayUnitHandler();

protected:
    
    virtual void setupDefaultTransferFunctions();

};

}

#endif
