#ifndef DVIEW_NMVOLUMEDISPLAYUNITHANDLER_H
#define DVIEW_NMVOLUMEDISPLAYUNITHANDLER_H

#include "singlevolumedisplayunithandler.h"

namespace dview {

 
                                                          
 
class NMVolumeDisplayUnitHandler : public SingleVolumeDisplayUnitHandler
{

    Q_OBJECT

public:
    NMVolumeDisplayUnitHandler(QObject *parent = nullptr);
    virtual ~NMVolumeDisplayUnitHandler();

protected:
    
    virtual void setupDefaultTransferFunctions();
};

} 

#endif 
