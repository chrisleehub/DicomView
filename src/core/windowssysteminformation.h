#ifndef DVIEWWINDOWSSYSTEMINFORMATION_H
#define DVIEWWINDOWSSYSTEMINFORMATION_H

#include "systeminformation.h"

#include <QStringList>

#include <Wbemidl.h>

namespace dview {

class WindowsSystemInformation : public SystemInformation {
public:
    WindowsSystemInformation();
    ~WindowsSystemInformation();
    
    OperatingSystem getOperatingSystem();
    bool isOperatingSystem64BitArchitecture();
    QString getOperatingSystemVersion();
    QString getOperatingSystemServicePackVersion();
    QString getOperatingSystemName();
    QString getOperatingSystemAsString();
    QString getOperatingSystemAsShortString();

    
    unsigned int getRAMTotalAmount();
    QList<unsigned int> getRAMModulesCapacity();
    QList<unsigned int> getRAMModulesFrequency();

    unsigned int getCPUNumberOfCores();
    
    
    QList<unsigned int> getCPUFrequencies();
    unsigned int getCPUL2CacheSize();

    QStringList getGPUBrand();
    QStringList getGPUModel();
    QList<unsigned int> getGPURAM();
    QStringList getGPUOpenGLCompatibilities();
    QString getGPUOpenGLVersion();
    QStringList getGPUDriverVersion();

    
    QStringList getScreenVendors();

    QStringList getHardDiskDevices();
    unsigned int getHardDiskCapacity(const QString &device); 
    unsigned int getHardDiskFreeSpace(const QString &device);
    bool doesOpticalDriveHaveWriteCapabilities();

    unsigned int getNetworkAdapterSpeed();

    bool isDesktopCompositionAvailable();
    bool isDesktopCompositionEnabled();

protected:
    
    virtual unsigned int getCPUNumberOfCoresFromEnvironmentVar();

    
    QString getOperatingSystemServicePackMajorVersion();

    
    QString getOperatingSystemServicePackMinorVersion();

protected:
    virtual IWbemClassObject* getNextObject(IEnumWbemClassObject *enumerator);
    virtual IEnumWbemClassObject* executeQuery(QString query);
    virtual bool getProperty(IWbemClassObject *object, QString propertyName, VARIANT *propertyVariant);
    IWbemServices* initializeAPI();
    virtual void uninitializeAPI(IWbemServices *services);
    virtual QString createOpenGLContextAndGetExtensions();
    virtual QString createOpenGLContextAndGetVersion();

protected:
    IWbemServices* m_api;

private:
    
    HMODULE getDesktopWindowManagerDLL();

private:
    
    static const LPCWSTR DesktopWindowManagerDLLName;

    
    typedef HRESULT (WINAPI* DwmIsCompositionEnabledType)(BOOL*);
};

}

#endif
