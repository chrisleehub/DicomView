// note: reviewed
﻿#ifndef PACSDEVICE
#define PACSDEVICE

#include <QString>

namespace dview {

 
                                                                                                     
                           

                                       
                         
                             
                                  

                                  
                                            
                            
                          

                
                                    
                                               
                               
                                     
                                                                              
                                                                                                           
   
class PacsDevice {
public:
    PacsDevice();

    
    void setAddress(const QString &address);
    QString getAddress() const;

    
    void setQueryRetrieveServicePort(int port);
    int getQueryRetrieveServicePort() const;

    
    void setAETitle(const QString &AETitle);
    QString getAETitle() const;

    
    void setDescription(const QString &description);
    QString getDescription() const;

    
    void setInstitution(const QString &institution);
    QString getInstitution() const;

    
    void setLocation(const QString &location);
    QString getLocation() const;

    
    void setDefault(bool isDefault);
    bool isDefault() const;

    
    void setID(const QString &id);
    QString getID() const;

    
    void setQueryRetrieveServiceEnabled(bool isQueryRetrieveServiceEnabled);
    bool isQueryRetrieveServiceEnabled() const;

    
    void setStoreServiceEnabled(bool isStoreServiceEnabled);
    bool isStoreServiceEnabled() const;

    
    void setStoreServicePort(int storeServicePort);
    int getStoreServicePort() const;

    
    bool isEmpty() const;

    
    bool isSamePacsDevice(const PacsDevice &pacsDevice) const;

    bool operator ==(const PacsDevice &device) const;

private:
    
    QString getKeyName() const;

    
    QStringList getDefaultPACSKeyNamesList() const;

private:
    QString m_AETitle;
    int m_queryRetrieveServicePort;
    QString m_address;
    QString m_description;
    QString m_institution;
    QString m_location;
    QString m_id;
    bool m_isQueryRetrieveServiceEnabled;
    bool m_isStoreServiceEnabled;
    int m_storeServicePort;
};

}
#endif
