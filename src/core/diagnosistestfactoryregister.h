#ifndef DVIEWDIAGNOSISTESTFACTORYREGISTER_H
#define DVIEWDIAGNOSISTESTFACTORYREGISTER_H

#include <QString>

#include "genericsingletonfactoryregister.h"
#include "diagnosistestfactory.h"
#include "logging.h"
#include <iostream>

namespace dview {

 
                                                                                                                                                
                                                      
            
         
                                                                                           
            
                                                                                            
   
template <class FactoryType>
class DiagnosisTestFactoryRegister : public GenericSingletonFactoryRegister<DiagnosisTest, FactoryType, QString, DiagnosisTestFactory, QObject> {
public:
    
    DiagnosisTestFactoryRegister(const QString &identifier)
     : GenericSingletonFactoryRegister<DiagnosisTest, FactoryType, QString, DiagnosisTestFactory, QObject>(identifier)
    {

    }
};

}

#endif
