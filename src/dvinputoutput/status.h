#ifndef STATUS
#define STATUS

#include <QString>

class OFCondition;

namespace dview {

 
                                                                          
                                                                                                                                          
                                                                                                                                                            
                                                                                                 
                                                        
                                                                                                                                                              
                                                                                                                                                               
                                                                                                                                                          
                                                                                                                                                              
            
   
class Status {

public:
    Status();

    
    
    QString text() const;

    
    
    
    Status setStatus(const OFCondition&);

    
    
    
    
    
    Status setStatus(QString, bool, int);

    
    
    bool good() const;

    
    
    int code() const;

private:
    QString m_descText;
    bool m_success;
    int m_numberError;
};
}; 
#endif
