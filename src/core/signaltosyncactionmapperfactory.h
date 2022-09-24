#ifndef DVIEWSIGNALTOSYNCACTIONMAPPERFACTORY_H
#define DVIEWSIGNALTOSYNCACTIONMAPPERFACTORY_H

#include "genericfactory.h"
#include "singleton.h"
#include "signaltosyncactionmapper.h"
#include "syncactionmetadata.h"

namespace dview {

 
                                                                                                                        
                                                                                                    
                                                                              
   
typedef Singleton<GenericFactory<SignalToSyncActionMapper, SyncActionMetaData> > SignalToSyncActionMapperFactory;

}

#endif
