#ifndef DVIEWSINGLETON_H
#define DVIEWSINGLETON_H

#include <QReadWriteLock>
#include <QThread>
#include <QWriteLocker>
#include <QCoreApplication>

namespace dview {

 
                                                                                                                                      
                                                                                                                 
                                              
         
                                                          
       
                                                               
                       
       
            
                                                                                                                                    
                                                                                                                                         
                                                                                                                                         
                                                
                                                                             
         
                                             
     
                          
                  
                                      
                      
                       
      
            
                                                                                                                                  
                                
                                                                                                                       
                                                       
                             
   
template <typename T>
class Singleton {

public:
    
    static T* instance()
    {
        static T theSingleInstance;
        return &theSingleInstance;
    }

protected:
    
    Singleton(){};
    
    Singleton(const Singleton& ){};
    
    Singleton &operator=(const Singleton &){};
};

 
                                                                                                                              
                                                                                        
                                                                                                                                       
                                                                                                                        
                                                                                                                  
                                                                                                                                    
            
                                                
 
template<typename T>
class SingletonPointer {

public:
    static T* instance()
    {
        if (m_theSinglePointer == NULL)
        {
            QWriteLocker locker(&m_pointerLock);
            
            if (m_theSinglePointer == NULL)
            {
                m_theSinglePointer = new T();
                m_theSinglePointer->connect(QCoreApplication::instance(), SIGNAL(aboutToQuit()), SLOT(deleteLater()));
            }
        }
        return m_theSinglePointer;
    }

protected:
    
    SingletonPointer(){};
    
    SingletonPointer(const SingletonPointer &){};
    
    SingletonPointer &operator=(const SingletonPointer &){};

private:
    static QReadWriteLock m_pointerLock;
    static T* m_theSinglePointer;
};

template<typename T> T* SingletonPointer<T>::m_theSinglePointer = NULL;
template<typename T> QReadWriteLock SingletonPointer<T>::m_pointerLock;
}

#endif
