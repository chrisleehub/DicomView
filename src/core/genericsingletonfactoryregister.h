#ifndef DVIEWGENERICSINGLETONFACTORYREGISTER_H
#define DVIEWGENERICSINGLETONFACTORYREGISTER_H

#include <QObject>

namespace dview {

 
                                                                                                                                    
                                                                                                                                
                                                                                                                 
                                                                                                         

                                                                                                                                           
                                                                                                                                          
                          
   
template <class AncestorType, class BaseClass, typename ClassIdentifier, class SingletonRegistry, class ParentType = QObject>
class GenericSingletonFactoryRegister {
public:
    
    
    
    GenericSingletonFactoryRegister(const ClassIdentifier &id)
    {
        SingletonRegistry::instance()->registerCreateFunction(id, createInstance);
    }

    
    static AncestorType* createInstance(ParentType *parent)
    {
        return dynamic_cast<AncestorType*>(new BaseClass(parent));
    }
};

}

#endif
