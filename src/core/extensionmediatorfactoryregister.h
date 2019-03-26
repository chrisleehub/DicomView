#ifndef DVIEWEXTENSIONMEDIATORFACTORYREGISTER_H
#define DVIEWEXTENSIONMEDIATORFACTORYREGISTER_H

#include <QString>

#include "extensionmediatorfactory.h"
#include "genericsingletonfactoryregister.h"

namespace dview {

template <class FactoryType>
class ExtensionMediatorFactoryRegister
                        : public GenericSingletonFactoryRegister<ExtensionMediator, FactoryType, QString, ExtensionMediatorFactory>
{
public:
    
    ExtensionMediatorFactoryRegister(const QString &identifier)
        :GenericSingletonFactoryRegister<ExtensionMediator, FactoryType, QString, ExtensionMediatorFactory>(identifier)
    {
    }
};

}

#endif
