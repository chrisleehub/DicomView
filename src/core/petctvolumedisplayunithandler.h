#ifndef DVIEWPETCTVOLUMEDISPLAYUNITHANDLER_H
#define DVIEWPETCTVOLUMEDISPLAYUNITHANDLER_H

#include "pairedvolumedisplayunithandler.h"

namespace dview {

 
                                                                                                                   
                                         
 
class PETCTVolumeDisplayUnitHandler : public PairedVolumeDisplayUnitHandler {

    Q_OBJECT

public:
    PETCTVolumeDisplayUnitHandler(QObject *parent = nullptr);
    virtual ~PETCTVolumeDisplayUnitHandler();

protected:
    
    virtual void setupDefaultTransferFunctions();
    virtual void updateMainDisplayUnitIndex();

private:
    
    VolumeDisplayUnit* getPETDisplayUnit() const;
};

} 

#endif
