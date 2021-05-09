#include "windowsfirewallaccess.h"
#include "logging.h"

#include <crtdbg.h>
#include <objbase.h>
#include <oleauto.h>
#include <stdio.h>

#include <QCoreApplication>

namespace dview {

WindowsFirewallAccess::WindowsFirewallAccess()
{
    m_status = FirewallAccess::FirewallUnknownStatus;
}

WindowsFirewallAccess::~WindowsFirewallAccess()
{
}

bool WindowsFirewallAccess::doesDicomViewerHaveAccesThroughFirewall()
{
    HRESULT result = S_OK;
    HRESULT comInitializationResult = E_FAIL;
    INetFwProfile* firewallProfile = NULL;
    bool access = false;

    comInitializationResult = initializeWindowsFirewallLibrary(0, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    
    
    
    
    if (comInitializationResult == RPC_E_CHANGED_MODE || comInitializationResult == S_OK || comInitializationResult == S_FALSE)
    {
        
        result = initializeWindowsFirewall(&firewallProfile);
        if (SUCCEEDED(result))
        {
            
            bool enabled;
            result = windowsFirewallIsOn(firewallProfile, &enabled);
            if (SUCCEEDED(result))
            {
                if (enabled)
                {
                    
                    bool exceptionsAllowed;
                    result = doesWindowsFirewallAllowExceptions(firewallProfile, &exceptionsAllowed);
                    if (SUCCEEDED(result))
                    {
                        if (exceptionsAllowed)
                        {
                            
                            BSTR DicomViewerExecutablePath = getDicomViewerExecutablePath();
                            result = isApplicationEnabledAtFirewall(firewallProfile, DicomViewerExecutablePath, &enabled);
                            delete[] DicomViewerExecutablePath;
                            if (SUCCEEDED(result))
                            {
                                if (enabled)
                                {
                                    
                                    access = true;
                                    m_status = FirewallAccess::FirewallIsAccessible;
                                }
                                else
                                {
                                    
                                    m_errorString = QObject::tr("Application is not in the firewall exceptions list");
                                    m_status = FirewallAccess::FirewallIsBlocking;
                                }
                            }
                            else
                            {
                                m_errorString = QObject::tr("Unable to check if application is in the firewall exceptions list");
                                m_status = FirewallAccess::FirewallError;
                            }
                        }
                        else
                        {
                            
                            m_errorString = QObject::tr("Windows firewall does not allow exceptions");
                            m_status = FirewallAccess::FirewallIsBlocking;
                        }
                    }
                    else
                    {
                        m_errorString = QObject::tr("Unable to check if firewall allows exceptions");
                        m_status = FirewallAccess::FirewallError;
                    }
                }
                else
                {
                    
                    m_status = FirewallAccess::FirewallIsAccessible;
                    access = true;
                }
            }
            else
            {
                m_errorString = QObject::tr("Unable to check if firewall is enabled");
                m_status = FirewallAccess::FirewallError;
            }
        }
        else
        {
            m_errorString = QObject::tr("Unable to initialize firewall");
            m_status = FirewallAccess::FirewallError;
        }
    }
    else
    {
        m_errorString = QObject::tr("Error initializing firewall library");
        m_status = FirewallAccess::FirewallError;
        ERROR_LOG(QString("Error inicialitzant la llibreria COM. CoInitializeEx ha fallat amb el codi %1\n").arg(comInitializationResult));
        CleanupWindowsFirewall(firewallProfile);
        return false;
    }

    UninitializeWindowsFirewallLibrary();
    CleanupWindowsFirewall(firewallProfile);
    return access;
}

HRESULT WindowsFirewallAccess::initializeWindowsFirewall(INetFwProfile **firewallProfile)
{
    HRESULT result = S_OK;
    INetFwMgr* firewallManager = NULL;
    INetFwPolicy* firewallPolicy = NULL;

    Q_ASSERT(firewallProfile != NULL);

    *firewallProfile = NULL;

    
    result = CoCreateInstance(__uuidof(NetFwMgr), NULL, CLSCTX_INPROC_SERVER, __uuidof(INetFwMgr), (void**)&firewallManager);
    if (FAILED(result))
    {
        ERROR_LOG(QString("CoCreateInstance ha fallat amb codi :%1\n").arg(result));
        return result;
    }

    
    result = firewallManager->get_LocalPolicy(&firewallPolicy);
    if (FAILED(result))
    {
        ERROR_LOG(QString("get_LocalPolicy ha fallat amb codi :%1\n").arg(result));
        return result;
    }

    
    result = firewallPolicy->get_CurrentProfile(firewallProfile);
    if (FAILED(result))
    {
        ERROR_LOG(QString("get_CurrentProfile ha fallat amb codi :%1\n").arg(result));
        if (firewallManager != NULL)
        {
            firewallManager->Release();
        }
        return result;
    }


    
    if (firewallPolicy != NULL)
    {
        firewallPolicy->Release();
    }

    
    if (firewallManager != NULL)
    {
        firewallManager->Release();
    }

    return result;
}

HRESULT WindowsFirewallAccess::windowsFirewallIsOn(INetFwProfile *firewallProfile, bool *firewallOn)
{
    HRESULT result = S_OK;
    VARIANT_BOOL firewallEnabled;

    Q_ASSERT(firewallProfile != NULL);
    Q_ASSERT(firewallOn != NULL);

    *firewallOn = false;

    
    
    
    
    result = firewallProfile->get_FirewallEnabled(&firewallEnabled);
    if (FAILED(result))
    {
        ERROR_LOG(QString("get_FirewallEnabled ha fallat: %1\n").arg(result));
    }

    
    
    
    if (firewallEnabled != VARIANT_FALSE)
    {
        *firewallOn = true;
    }
    else
    {
        *firewallOn = false;
    }

    return result;
}

HRESULT WindowsFirewallAccess::doesWindowsFirewallAllowExceptions(INetFwProfile *firewallProfile, bool *exceptionsAllowed)
{
    HRESULT result = S_OK;
    VARIANT_BOOL exceptionsNotAllowed;

    Q_ASSERT(firewallProfile != NULL);
    Q_ASSERT(exceptionsAllowed != NULL);

    *exceptionsAllowed = false;

    
    
    
    
    result = firewallProfile->get_ExceptionsNotAllowed(&exceptionsNotAllowed);
    if (FAILED(result))
    {
        ERROR_LOG(QString("get_ExceptionsNotAllowed ha fallat: %1\n").arg(result));
    }
    
    
    
    if (exceptionsNotAllowed != VARIANT_FALSE)
    {
        *exceptionsAllowed = false;
    }
    else
    {
        *exceptionsAllowed = true;
    }

    return result;
}

HRESULT WindowsFirewallAccess::isApplicationEnabledAtFirewall(INetFwProfile *firewallProfile,
                                                              BSTR          firewallProcessImageFileName,
                                                              bool          *firewallApplicationEnabled)
{
    

    HRESULT result = S_OK;
    VARIANT_BOOL firewallEnabled;
    INetFwAuthorizedApplication *firewallApplication = NULL;
    INetFwAuthorizedApplications *firewallApplications = NULL;

    Q_ASSERT(firewallProfile != NULL);
    Q_ASSERT(firewallProcessImageFileName != NULL);
    Q_ASSERT(firewallApplicationEnabled != NULL);

    *firewallApplicationEnabled = false;

    
    result = firewallProfile->get_AuthorizedApplications(&firewallApplications);
    if (FAILED(result))
    {
        ERROR_LOG(QString("get_AuthorizedApplications ha fallat: %1\n").arg(result));
    }
    else
    {
        
        result = firewallApplications->Item(firewallProcessImageFileName, &firewallApplication);
        if (SUCCEEDED(result))
        {
            
            result = firewallApplication->get_Enabled(&firewallEnabled);
            if (FAILED(result))
            {
                ERROR_LOG(QString("get_Enabled failed: %1\n").arg(result));
            }
            else if (firewallEnabled != VARIANT_FALSE)
            {
                
                *firewallApplicationEnabled = true;
            }
        }
        else
        {
            
            result = S_OK;
        }
    }

    
    if (firewallApplication != NULL)
    {
        firewallApplication->Release();
    }

    
    if (firewallApplications != NULL)
    {
        firewallApplications->Release();
    }

    return result;
}

BSTR WindowsFirewallAccess::getDicomViewerExecutablePath()
{
    QString path;
    path = QCoreApplication::applicationDirPath().replace("/","\\") + "\\dicomviewer.exe";

    return fromQStringToBSTR(path); 
}

BSTR WindowsFirewallAccess::fromQStringToBSTR(const QString &string)
{
    BSTR result = new WCHAR[string.size() + 1];
    int size = string.toWCharArray(result);
    result[size] = '\0';
    return result;
}

HRESULT WindowsFirewallAccess::initializeWindowsFirewallLibrary(LPVOID pvReserved, DWORD dwCoInit)
{
    return CoInitializeEx(pvReserved, dwCoInit);
}

void WindowsFirewallAccess::UninitializeWindowsFirewallLibrary()
{
    CoUninitialize();
}

void WindowsFirewallAccess::CleanupWindowsFirewall(INetFwProfile *firewallProfile)
{

    if (firewallProfile != NULL)
    {
        firewallProfile->Release();
    }
}

}
