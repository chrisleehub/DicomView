#ifndef DVIEWSYSTEMINFORMATION_H
#define DVIEWSYSTEMINFORMATION_H


#include <QStringList>
#include <QSize>

namespace dview {

class SystemInformation {
public:
    enum OperatingSystem { OSWindows, OSMac, OSLinux };
    
    
    virtual ~SystemInformation();

    
    static SystemInformation* newInstance();

    virtual OperatingSystem getOperatingSystem();
    
    
    virtual bool isOperatingSystem64BitArchitecture();
    
    virtual QString getOperatingSystemVersion();
    
    
    virtual QString getOperatingSystemServicePackVersion();
    
    
    virtual QString getOperatingSystemAsString();

    
    virtual QString getOperatingSystemAsShortString();
    
    
    virtual unsigned int getRAMTotalAmount();
    
    
    virtual QList<unsigned int> getRAMModulesCapacity();
    
    
    virtual QList<unsigned int> getRAMModulesFrequency();

    virtual unsigned int getCPUNumberOfCores();
    virtual QList<unsigned int> getCPUFrequencies();
    virtual unsigned int getCPUL2CacheSize(); 

    virtual QStringList getGPUBrand();
    virtual QStringList getGPUModel();
    virtual QList<unsigned int> getGPURAM();
    virtual QStringList getGPUOpenGLCompatibilities();
    virtual QString getGPUOpenGLVersion();
    virtual QStringList getGPUDriverVersion();

    
    QList<QSize> getScreenResolutions();
    virtual QStringList getScreenVendors();

    virtual QStringList getHardDiskDevices();
    virtual unsigned int getHardDiskCapacity(const QString &device);
    virtual unsigned int getHardDiskFreeSpace(const QString &device);
    virtual bool doesOpticalDriveHaveWriteCapabilities();

    virtual unsigned int getNetworkAdapterSpeed();

    
    
    virtual bool isDesktopCompositionAvailable();

    
    virtual bool isDesktopCompositionEnabled();

protected:
    SystemInformation();
};

}

#endif
