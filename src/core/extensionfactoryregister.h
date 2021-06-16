#ifndef DVIEWEXTENSIONFACTORYREGISTER_H
#define DVIEWEXTENSIONFACTORYREGISTER_H

#include <QWidget>
#include <QString>

#include "genericsingletonfactoryregister.h"
#include "extensionfactory.h"
#include "logging.h"

namespace dview {

 
                                                                                                                                 
                                                  
            
         
                                                                               
            
                                                                                          
   
template <class FactoryType>
class ExtensionFactoryRegister : public GenericSingletonFactoryRegister<QWidget, FactoryType, QString, ExtensionFactory, QWidget> {
public:
    
    ExtensionFactoryRegister(const QString &identifier)
        :GenericSingletonFactoryRegister<QWidget, FactoryType, QString, ExtensionFactory, QWidget>(identifier)
    {

    }
};

}

#endif
