#ifndef DVIEWGENERICFACTORY_H
#define DVIEWGENERICFACTORY_H

#include <QMap>
#include <QObject>
#include <QList>

namespace dview {

 
                                                                     
                                                                                                                          
                                                                                                                            

                                                                                                                         
                                                                                                                          
                                                                                                                              
                   

                                                                                                                                     
                                              

                          
         
                                                                                                                                
                                                                 

                             

                                                                         
                                                                                  

                                                  
                                                         

                                                                                                            

                                                                                             
            
                                                                                              

                                                                                                                                      

                                                                                                                   
                                                                                                                                       
                                                                 
                                        
                         
   
template <class BaseClass, typename ClassIdentifier, class ParentType = QObject>
class GenericFactory {
    typedef BaseClass* (*BaseClassCreateFunction)(ParentType*);
    typedef QMap<ClassIdentifier, BaseClassCreateFunction> FunctionRegistry;

public:
    
    GenericFactory(){}

    
    
    
    
    
    void registerCreateFunction(const ClassIdentifier &className, BaseClassCreateFunction function)
    {
        m_registry.insert(className, function);
    }

    
    
    
    
    BaseClass* create(const ClassIdentifier &className, ParentType *parent = 0) const
    {
        BaseClass *theObject = NULL;

        typename FunctionRegistry::const_iterator regEntry = m_registry.find(className);

        if (regEntry != m_registry.end())
        {
            try
            {
                theObject = regEntry.value()(parent);
            }
            catch (const std::bad_alloc&)
            {
                theObject = NULL;
            }
        }
        return theObject;
    }

    QList<ClassIdentifier> getFactoryIdentifiersList() const
    {
        return m_registry.keys();
    }

private:
    FunctionRegistry m_registry;
};

}

#endif
