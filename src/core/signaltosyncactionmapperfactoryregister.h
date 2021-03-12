#ifndef DVIEWSIGNALTOSYNCACTIONMAPPERFACTORYREGISTER_H
#define DVIEWSIGNALTOSYNCACTIONMAPPERFACTORYREGISTER_H

#include "genericsingletonfactoryregister.h"
#include "signaltosyncactionmapperfactory.h"

#include "logging.h"

namespace dview {

 
                                                                                                                              
                                                                                                                              
            
         
                                                                                                                                                                                 
            
                                                                                                                                      
   
template <class FactoryType>
class SignalToSyncActionMapperFactoryRegister : 
    public GenericSingletonFactoryRegister<SignalToSyncActionMapper, FactoryType, SyncActionMetaData, SignalToSyncActionMapperFactory, QObject> {

public:
    SignalToSyncActionMapperFactoryRegister(const SyncActionMetaData &identifier)
     : GenericSingletonFactoryRegister<SignalToSyncActionMapper, FactoryType, SyncActionMetaData, SignalToSyncActionMapperFactory, QObject>(identifier)
    {
        DEBUG_LOG("SignalToSyncActionMapperFactoryRegister" + identifier.getName());
    }
};

} 

#endif
