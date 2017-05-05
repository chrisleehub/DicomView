#ifndef DVIEWEXTENSIONMEDIATORFACTORY_H
#define DVIEWEXTENSIONMEDIATORFACTORY_H

#include <QString>

#include "genericfactory.h"
#include "singleton.h"
#include "extensionmediator.h"

namespace dview {

typedef Singleton<GenericFactory<ExtensionMediator, QString> > ExtensionMediatorFactory;

}

#endif
