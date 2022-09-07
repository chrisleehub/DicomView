#ifndef DVIEWSETTINGSPARSER_H
#define DVIEWSETTINGSPARSER_H

#include "singleton.h"

#include <QMap>

namespace dview {

 
                                                                
                                                                         
                                            

                                                                             
                                                   

                                              

                                                           
                                                                  
                                                            
                                                           
                                                            
                                                           
                                   
                                                 

                                            

                                                                                                   

                              

                                                                                                       
                                                                                                      
                                             

                            

              

       
                                                           
                                                                                  
                                                                    
                                                                                      

             

                                                                                                            
                          
                                                                  

                                                             
                        
                                                                                    
   
class SettingsParser : public Singleton<SettingsParser> {
public:
    
    QString parse(const QString &stringToParse);

protected:
    
    
    friend class Singleton<SettingsParser>;
    SettingsParser();
    ~SettingsParser();

private:
    
    void initializeParseableStringsTable();

    
    
    
    
    
    
    
    
    bool isIPv4Address(const QString &ipAddress);

    
    
    
    
    
    QStringList getLocalHostIPv4Addresses();

private:
    
    QMap<QString, QString> m_parseableStringsTable;

};

} 

#endif
