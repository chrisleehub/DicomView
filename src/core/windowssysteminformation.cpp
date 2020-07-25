#include "windowssysteminformation.h"

#include "logging.h"


#include <QList>
#include <QByteArray>

#include <QtOpenGL/QGLWidget>


#include <windows.h>


#include <comdef.h>

namespace dview {

const LPCWSTR WindowsSystemInformation::DesktopWindowManagerDLLName = L"Dwmapi.dll";

WindowsSystemInformation::WindowsSystemInformation()
{
    m_api = NULL;
}

WindowsSystemInformation::~WindowsSystemInformation()
{
    uninitializeAPI(m_api);
}

WindowsSystemInformation::OperatingSystem WindowsSystemInformation::getOperatingSystem()
{
    return SystemInformation::OSWindows;
}

bool WindowsSystemInformation::isOperatingSystem64BitArchitecture()
{
    
    
    
    
    
    

    BOOL is64Bit = FALSE;

    #if defined(Q_OS_WIN64)

        is64Bit = true;

    #elif defined(Q_OS_WIN32)
        
        IsWow64Process(GetCurrentProcess(), &is64Bit);

    #endif

    return is64Bit != FALSE;
}

QString WindowsSystemInformation::getOperatingSystemVersion()
{
    QString operatingSystemVersion = "";
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_OperatingSystem");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        if (getProperty(object, "Version", &variantProperty))
        {
            operatingSystemVersion = QString().fromWCharArray(variantProperty.bstrVal);
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return operatingSystemVersion;
}

QString WindowsSystemInformation::getOperatingSystemServicePackVersion()
{
    QString servicePackVersion = "";
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_OperatingSystem");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        if (getProperty(object, "CSDVersion", &variantProperty))
        {
            servicePackVersion = QString().fromWCharArray(variantProperty.bstrVal);
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return servicePackVersion;
}

QString WindowsSystemInformation::getOperatingSystemName()
{
    QString operatingSystemVersion = "";
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_OperatingSystem");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        if (getProperty(object, "Caption", &variantProperty))
        {
            operatingSystemVersion = QString().fromWCharArray(variantProperty.bstrVal);
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return operatingSystemVersion;
}


QString WindowsSystemInformation::getOperatingSystemAsString()
{
    QString architecture;
    isOperatingSystem64BitArchitecture()? architecture = "64-bit" : architecture = "32-bit";
    QString servicePack = getOperatingSystemServicePackVersion();
    if (!servicePack.isEmpty())
    {
        servicePack = "(" + servicePack + ")";
    }
    
    return getOperatingSystemName() + ", " + architecture + " " + servicePack;
}

QString WindowsSystemInformation::getOperatingSystemAsShortString()
{
    QString output = "win-";

    if (isOperatingSystem64BitArchitecture())
    {
        output += "64bit";
    }
    else
    {
        output += "32bit";
    }

    output += "-" + getOperatingSystemVersion();
    output += "-SP" + getOperatingSystemServicePackMajorVersion() + "." + getOperatingSystemServicePackMinorVersion();
    return output;
}

QString WindowsSystemInformation::getOperatingSystemServicePackMajorVersion()
{
    QString servicePackMajorVersion = "";
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_OperatingSystem");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        if (getProperty(object, "ServicePackMajorVersion", &variantProperty))
        {
            servicePackMajorVersion = QString::number(variantProperty.uintVal);
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return servicePackMajorVersion;
}

QString WindowsSystemInformation::getOperatingSystemServicePackMinorVersion()
{
    QString servicePackMajorVersion = "";
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_OperatingSystem");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        if (getProperty(object, "ServicePackMinorVersion", &variantProperty))
        {
            servicePackMajorVersion = QString::number(variantProperty.uintVal);
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return servicePackMajorVersion;
}


unsigned int WindowsSystemInformation::getRAMTotalAmount()
{
    unsigned int RAMTotalAmount = 0;
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_ComputerSystem");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        
        if (getProperty(object, "TotalPhysicalMemory", &variantProperty))
        {
            BSTR TotalPhysicalMemory = variantProperty.bstrVal;
            long long LRAMTotalAmount = QString().fromWCharArray(TotalPhysicalMemory).toLongLong();
            RAMTotalAmount = LRAMTotalAmount / (1024.0 * 1024.0);
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return RAMTotalAmount;
}

QList<unsigned int> WindowsSystemInformation::getRAMModulesCapacity()
{
    QList<unsigned int> RAMModulesCapacity;
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_PhysicalMemory");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        
        if (getProperty(object, "Capacity", &variantProperty))
        {
            long long LRAMTotalModuleAmount = QString().fromWCharArray(variantProperty.bstrVal).toLongLong();
            RAMModulesCapacity.append(LRAMTotalModuleAmount / (1024.0 * 1024.0));
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return RAMModulesCapacity;
}

QList<unsigned int> WindowsSystemInformation::getRAMModulesFrequency()
{
    QList<unsigned int> RAMModulesFrequency;
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_PhysicalMemory");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        
        if (getProperty(object, "Speed", &variantProperty))
        {
            RAMModulesFrequency.append(variantProperty.uintVal);
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return RAMModulesFrequency;
}

unsigned int WindowsSystemInformation::getCPUNumberOfCores()
{
    
    unsigned int CPUNumberOfCores = 0;
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_Processor");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        
        if (getProperty(object, "NumberOfCores", &variantProperty))
        {
            CPUNumberOfCores += variantProperty.uintVal;
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }

    
    if (CPUNumberOfCores == 0)
    {
        CPUNumberOfCores = getCPUNumberOfCoresFromEnvironmentVar();
    }

    return CPUNumberOfCores;
}

unsigned int WindowsSystemInformation::getCPUNumberOfCoresFromEnvironmentVar()
{
    return qgetenv("NUMBER_OF_PROCESSORS").toInt();
}

QList<unsigned int> WindowsSystemInformation::getCPUFrequencies()
{
    QList<unsigned int> CPUFrequencies;
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_Processor");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        
        
        if (getProperty(object, "MaxClockSpeed", &variantProperty))
        {
            CPUFrequencies.append(variantProperty.uintVal);
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return CPUFrequencies;
}

unsigned int WindowsSystemInformation::getCPUL2CacheSize()
{
    unsigned int cacheSize = 0;
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_Processor");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        
        if (getProperty(object, "L2CacheSize", &variantProperty))
        {
            cacheSize = variantProperty.uintVal;
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return cacheSize;
}

QStringList WindowsSystemInformation::getGPUBrand()
{
    QStringList GPUBrand;
    
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_VideoController");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        if (getProperty(object, "AdapterCompatibility", &variantProperty))
        {
            GPUBrand << QString::fromWCharArray(variantProperty.bstrVal);
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return GPUBrand;
}

QStringList WindowsSystemInformation::getGPUModel()
{
    QStringList GPUModel;
    
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_VideoController");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);

        if (getProperty(object, "Name", &variantProperty))
        {
            GPUModel << QString::fromWCharArray(variantProperty.bstrVal);
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return GPUModel;
}

QList<unsigned int> WindowsSystemInformation::getGPURAM()
{
    QList<unsigned int> GPURAM;
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_VideoController");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        if (getProperty(object, "AdapterRAM", &variantProperty))
        {
            GPURAM << variantProperty.uintVal / (1024 * 1024);
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return GPURAM;
}

QStringList WindowsSystemInformation::getGPUOpenGLCompatibilities()
{
    QString extensions = createOpenGLContextAndGetExtensions();
    return extensions.split(" ");
}

QString WindowsSystemInformation::getGPUOpenGLVersion()
{
    return createOpenGLContextAndGetVersion();
}

QStringList WindowsSystemInformation::getGPUDriverVersion()
{
    QStringList driverVersion;
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_VideoController");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);
        QString driverVersionString = "";

        if (getProperty(object, "DriverVersion", &variantProperty))
        {
            driverVersionString = QString::fromWCharArray(variantProperty.bstrVal);
            VariantClear(&variantProperty);
        }

        driverVersion << driverVersionString;

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return driverVersion;
}

QStringList WindowsSystemInformation::getScreenVendors()
{
    QStringList screenVendors;
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_DesktopMonitor");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);

        if (getProperty(object, "MonitorManufacturer", &variantProperty))
        {
            screenVendors.append(QString::fromWCharArray(variantProperty.bstrVal));
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return screenVendors;
}

QStringList WindowsSystemInformation::getHardDiskDevices()
{
    QStringList devices;
    IEnumWbemClassObject* enumerator = executeQuery("SELECT * FROM Win32_LogicalDisk");

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);

        if (getProperty(object, "DeviceID", &variantProperty))
        {
            QString device = QString::fromWCharArray(variantProperty.bstrVal);
            VariantClear(&variantProperty);
            devices.append(device);
        }
        
        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return devices;
}

unsigned int WindowsSystemInformation::getHardDiskCapacity(const QString &device)
{
    unsigned int hardDiskCapacity = 0;
    IEnumWbemClassObject* enumerator = executeQuery(QString("SELECT * FROM Win32_LogicalDisk WHERE DeviceID LIKE '%1'").arg(device));

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);

        if (getProperty(object, "Size", &variantProperty))
        {
            unsigned long long size = QString::fromWCharArray(variantProperty.bstrVal).toULongLong();
            VariantClear(&variantProperty);
            hardDiskCapacity = size / (1024.0 * 1024.0);
        }
        
        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return hardDiskCapacity;
}

unsigned int WindowsSystemInformation::getHardDiskFreeSpace(const QString &device)
{
    unsigned int hardDiskFreeSpace = 0;
    IEnumWbemClassObject* enumerator = executeQuery(QString("SELECT * FROM Win32_LogicalDisk WHERE DeviceID LIKE '%1'").arg(device));
    IWbemClassObject* object = getNextObject(enumerator);

    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);

        if (getProperty(object, "FreeSpace", &variantProperty))
        {
            QString string = QString::fromWCharArray(variantProperty.bstrVal);
            unsigned long long size = string.toULongLong();
            VariantClear(&variantProperty);
            hardDiskFreeSpace = size / (1024.0 * 1024.0);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return hardDiskFreeSpace;
}

bool WindowsSystemInformation::doesOpticalDriveHaveWriteCapabilities()
{
    bool canWrite = false;

    IEnumWbemClassObject* enumerator = executeQuery(QString("SELECT * FROM Win32_CDROMDrive"));
    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);

        if (getProperty(object, "Capabilities", &variantProperty))
        {
            SAFEARRAY *capabilities = variantProperty.parray;
            
            unsigned long elements = capabilities->rgsabound[0].cElements;

            unsigned int index = 0;
            while (!canWrite && index < elements)
            {
                unsigned int capability = ((unsigned int*)capabilities->pvData)[index++];
                
                if (capability == 4)
                {
                    canWrite = true;
                }
            }
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }
    return canWrite;
}

unsigned int WindowsSystemInformation::getNetworkAdapterSpeed()
{
    unsigned int networkAdapterSpeed = 0;
    
    
    IEnumWbemClassObject* enumerator = executeQuery(QString("SELECT * FROM Win32_NetworkAdapter WHERE NetConnectionStatus = 2 OR NetConnectionStatus = 9"));

    

    IWbemClassObject* object = getNextObject(enumerator);
    while (object)
    {
        VARIANT variantProperty;
        VariantInit(&variantProperty);

        if (getProperty(object, "Speed", &variantProperty))
        {
            QString speed = QString::fromWCharArray(variantProperty.bstrVal);
            networkAdapterSpeed = speed.toUInt() / 1000000;
            VariantClear(&variantProperty);
        }

        object->Release();
        object = getNextObject(enumerator);
    }

    if (enumerator)
    {
        enumerator->Release();
    }

    return networkAdapterSpeed;
}

bool WindowsSystemInformation::isDesktopCompositionAvailable()
{
    HMODULE dwmDLL = getDesktopWindowManagerDLL();
    if (dwmDLL == NULL)
    {
        return false;
    }
    else
    {
        return true;
    }
}

bool WindowsSystemInformation::isDesktopCompositionEnabled()
{
    bool enabled = false;
    HMODULE dwmDLL = getDesktopWindowManagerDLL();
    if (dwmDLL != NULL)
    {
        DwmIsCompositionEnabledType DwmIsCompositionEnabledFunctionPointer = (DwmIsCompositionEnabledType)GetProcAddress(dwmDLL, "DwmIsCompositionEnabled");
        if (DwmIsCompositionEnabledFunctionPointer == NULL)
        {
            DEBUG_LOG("GetProcAddress() failed for [DwmIsCompositionEnabled] function");
        }
        else
        {
            HRESULT result = S_OK;
            BOOL compositionIsEnabled;
            result = DwmIsCompositionEnabledFunctionPointer(&compositionIsEnabled);
            if (FAILED(result))
            {
                DEBUG_LOG(QString("DwmIsCompositionEnabled() call returned failed result: %1. compositionIsEnabled: %2").arg(result).arg(compositionIsEnabled));
                ERROR_LOG(QString("DwmIsCompositionEnabled() call returned failed result: %1. compositionIsEnabled: %2").arg(result).arg(compositionIsEnabled));
            }

            if (compositionIsEnabled)
            {
                enabled = true;
            }
        }
    }
    
    return enabled;
}

IWbemClassObject* WindowsSystemInformation::getNextObject(IEnumWbemClassObject *enumerator)
{
    
    if (!enumerator)
    {
        return NULL;
    }

    ULONG returned = 0;
    IWbemClassObject *object;
    HRESULT result = enumerator->Next(WBEM_INFINITE, 1, &object, &returned);
    if (FAILED(result) || returned == 0)
    {
        
        object = NULL;
    }
    return object;
}

IEnumWbemClassObject* WindowsSystemInformation::executeQuery(QString query)
{
    if (!m_api)
    {
        m_api = initializeAPI();
        if (!m_api)
        {
            WARN_LOG("No s'ha pogut inicialitzar l'API per WMI.");
            return NULL;
        }
    }

    HRESULT result;
    IEnumWbemClassObject* enumerator = NULL;
    QByteArray byteArrayQuery = query.toLocal8Bit();

    result = m_api->ExecQuery(bstr_t("WQL"), bstr_t(byteArrayQuery.data()),
                              WBEM_FLAG_FORWARD_ONLY | WBEM_FLAG_RETURN_IMMEDIATELY, NULL, &enumerator);
    
    if (FAILED(result))
    {
        enumerator = NULL;
    }

    return enumerator;
}

bool WindowsSystemInformation::getProperty(IWbemClassObject *object, QString propertyName, VARIANT *propertyVariant)
{
    QByteArray byteArrayQuery = propertyName.toLocal8Bit();
    HRESULT result = object->Get(bstr_t(byteArrayQuery.data()), 0, propertyVariant, 0, 0);
    return  propertyVariant->vt != VT_NULL && SUCCEEDED(result);
}

IWbemServices* WindowsSystemInformation::initializeAPI()
{
    HRESULT result;
    IWbemLocator *locator = NULL;
    IWbemServices *services = NULL;

    
    result =  CoInitializeEx(0, COINIT_APARTMENTTHREADED);
    if (FAILED(result))
    {
        ERROR_LOG(QString("Failed to initialize COM library. Error code = %1").arg(result));
        return NULL;
    }
    
    
    
    
    
    
    result = CoCreateInstance(CLSID_WbemLocator, 0, CLSCTX_INPROC_SERVER, IID_IWbemLocator, (LPVOID *) &locator);
 
    if (FAILED(result))
    {
        ERROR_LOG(QString("Failed to create IWbemLocator object. Err code = %1").arg(result));
        CoUninitialize();
        return services;
    }

    

    
    
    
    result = locator->ConnectServer(_bstr_t(L"ROOT\\CIMV2"), NULL, NULL, NULL, NULL, NULL, NULL, &services); 
    
    if (FAILED(result))
    {
        ERROR_LOG(QString("Could not connect. Error code = %1").arg(result));
        locator->Release(); 
        locator = NULL;
        services = NULL;
        CoUninitialize();
        return services;
    }

    DEBUG_LOG("Connected to ROOT\\CIMV2 WMI namespace");

    

    
    
    result = CoSetProxyBlanket(services, RPC_C_AUTHN_WINNT, RPC_C_AUTHZ_NONE, NULL, RPC_C_AUTHN_LEVEL_CALL, RPC_C_IMP_LEVEL_IMPERSONATE, NULL, EOAC_NONE);

    locator->Release();
    locator = NULL;

    if (FAILED(result))
    {
        ERROR_LOG(QString("Could not set proxy blanket. Error code = %1").arg(result));
        services->Release();
        services = NULL;
        CoUninitialize();
    }

    return services;
}

void WindowsSystemInformation::uninitializeAPI(IWbemServices *services)
{
    if (services)
    {
        services->Release();
        services = NULL;
    }
    CoUninitialize();
}

QString WindowsSystemInformation::createOpenGLContextAndGetExtensions()
{
    
    
    
    QGLWidget window;
    window.makeCurrent();

    return QString((const char*)glGetString(GL_EXTENSIONS));
}

QString WindowsSystemInformation::createOpenGLContextAndGetVersion()
{
    
    
    
    QGLWidget window;
    window.makeCurrent();

    return QString((const char*)glGetString(GL_VERSION));
}

HMODULE WindowsSystemInformation::getDesktopWindowManagerDLL()
{
    return LoadLibrary(DesktopWindowManagerDLLName);
}

}
