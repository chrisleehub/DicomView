#ifndef DVIEWFIREWALLACCESS_H
#define DVIEWFIREWALLACCESS_H

#include <QString>

namespace dview {

 
                                                                            
                                                                                                                   
                                                  
   
class FirewallAccess {
public:
    enum FirewallStatus { FirewallIsAccessible, FirewallIsBlocking, FirewallError, FirewallUnknownStatus };

    virtual ~FirewallAccess();

    
    static FirewallAccess* newInstance();

    virtual bool doesDicomViewerHaveAccesThroughFirewall();

    QString getErrorString();
    FirewallStatus getStatus();

protected:
    
    FirewallAccess();

protected:
    
    FirewallStatus m_status;
    
    QString m_errorString;
};

} 

#endif
