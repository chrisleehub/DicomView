
#include "systemrequirements.h"

namespace dview {

SystemRequirements::SystemRequirements()
{
    m_minimumNumberOfCores = 4;
    m_minimumCoreSpeed = 2100; 
    m_minimumGPURAM = 256; 
    m_minimumGPUOpenGLVersion = "3.2";
    m_minimumOSVersion = "6.1"; 
    m_minimum32bitServicePackVersion = 1; 
    m_minimum64bitServicePackVersion = 1; 
    m_minimumRAM = 4000; 
    m_minimumScreenWidth = 1280; 

    
    
    
    m_minimumDiskSpace = 5120; 

    m_doesOpticalDriveNeedsToWrite = true;
}

SystemRequirements::~SystemRequirements()
{
}

unsigned int SystemRequirements::getMinimumCPUNumberOfCores()
{
    return m_minimumNumberOfCores;
}

unsigned int SystemRequirements::getMinimumCPUFrequency()
{
    return m_minimumCoreSpeed;
}

QStringList SystemRequirements::getMinimumGPUOpenGLCompatibilities()
{
    return m_minimumOpenGLExtensions;
}

QString SystemRequirements::getMinimumGPUOpenGLVersion()
{
    return m_minimumGPUOpenGLVersion;
}

unsigned int SystemRequirements::getMinimumGPURAM()
{
    return m_minimumGPURAM;
}

unsigned int SystemRequirements::getMinimumHardDiskFreeSpace()
{
    return m_minimumDiskSpace;
}

QString SystemRequirements::getMinimumOperatingSystemVersion()
{
    return m_minimumOSVersion;
}

unsigned int SystemRequirements::getMinimum32bitOperatingSystemServicePackVersion()
{
    return m_minimum32bitServicePackVersion;
}

unsigned int SystemRequirements::getMinimum64bitOperatingSystemServicePackVersion()
{
    return m_minimum64bitServicePackVersion;
}

bool SystemRequirements::doesOperatingSystemNeedToBe64BitArchitecutre()
{
    return m_doesOperatingSystemNeedToBe64BitArchitecutre;
}

unsigned int SystemRequirements::getMinimumRAMTotalAmount()
{
    return m_minimumRAM;
}

unsigned int SystemRequirements::getMinimumScreenWidth()
{
    return m_minimumScreenWidth;
}

bool SystemRequirements::doesOpticalDriveNeedWriteCapabilities()
{
    return m_doesOpticalDriveNeedsToWrite;
}

}
