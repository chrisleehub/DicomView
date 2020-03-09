#ifndef DVIEWWINDOWSFIREWALLACCESS_H
#define DVIEWWINDOWSFIREWALLACCESS_H

#include "firewallaccess.h"
#include <windows.h>
#include <netfw.h>
#include <QString>

namespace dview {

 
                                                                                 
   
class WindowsFirewallAccess : public FirewallAccess {
public:
    WindowsFirewallAccess();
    ~WindowsFirewallAccess();

    bool doesDicomViewerHaveAccesThroughFirewall();

protected:
    
    
    virtual HRESULT initializeWindowsFirewall(INetFwProfile **firewallProfile);

    
    virtual HRESULT windowsFirewallIsOn(INetFwProfile *firewallProfile, bool *firewallOn);

    
    virtual HRESULT doesWindowsFirewallAllowExceptions(INetFwProfile *firewallProfile, bool *exceptionsAllowed);

    
    
    
    virtual HRESULT isApplicationEnabledAtFirewall(INetFwProfile *firewallProfile, BSTR firewallProcessImageFileName, bool *firewallApplicationEnabled);

    
    virtual BSTR getDicomViewerExecutablePath();

    
    
    virtual BSTR fromQStringToBSTR(const QString &string);

    
    
    virtual HRESULT initializeWindowsFirewallLibrary(LPVOID pvReserved, DWORD dwCoInit);

    
    virtual void UninitializeWindowsFirewallLibrary();

    
    virtual void CleanupWindowsFirewall(INetFwProfile *firewallProfile);

};

} 

#endif
