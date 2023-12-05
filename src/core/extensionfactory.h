#ifndef DVIEWEXTENSIONFACTORY_H
#define DVIEWEXTENSIONFACTORY_H

#include "genericfactory.h"
#include "singleton.h"

#include <QString>
#include <QWidget>

namespace dview {

 
                                                                             
                                                                                                                                            
   
typedef Singleton<GenericFactory<QWidget, QString, QWidget> > ExtensionFactory;

}

#endif
