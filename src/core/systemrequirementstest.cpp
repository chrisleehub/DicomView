
#include "systemrequirementstest.h"
#include "systemrequirements.h"
#include "dicomviewerapplication.h"


#include <QString>
#include <QList>
#include <QStringList>
#include <QSize>

namespace dview {

SystemRequirementsTest::SystemRequirementsTest(QObject *parent)
 : DiagnosisTest(parent)
{
}

SystemRequirementsTest::~SystemRequirementsTest()
{
}

DiagnosisTestResult SystemRequirementsTest::run()
{
    
    SystemRequirements *requirements = getSystemRequirements();
    const unsigned int MinimumNumberOfCores = requirements->getMinimumCPUNumberOfCores();
    const unsigned int MinimumCoreSpeed = requirements->getMinimumCPUFrequency();
    const unsigned int MinimumGPURAM = requirements->getMinimumGPURAM();
    const QStringList MinimumGPUOpenGLExtensions = requirements->getMinimumGPUOpenGLCompatibilities();
    const QString MinimumGPUOpenGLVersion = requirements->getMinimumGPUOpenGLVersion();
    const QString MinimumOSVersion = requirements->getMinimumOperatingSystemVersion();
    const unsigned int MinimumRAM = requirements->getMinimumRAMTotalAmount();
    const unsigned int MinimumScreenWidth = requirements->getMinimumScreenWidth();
    const unsigned int MinimumDiskSpace = requirements->getMinimumHardDiskFreeSpace();

    
    const QString whichHardDisk = "C:";

    SystemInformation *system = SystemInformation::newInstance();
    DiagnosisTestResult result;
    
    
    
    unsigned int numberOfCores = getCPUNumberOfCores(system);
    if (numberOfCores < MinimumNumberOfCores)
    {
        DiagnosisTestProblem problem;
        problem.setState(DiagnosisTestProblem::Error);
        problem.setDescription(tr("The computer has %1 cores, and the minimum required is %2").arg(numberOfCores).arg(MinimumNumberOfCores));
        problem.setSolution(tr("Update computer's hardware"));
        result.addError(problem);
    }
    else
    {
        
        
        QList<unsigned int> cpuFrequencies = getCPUFrequencies(system);
        unsigned int maximumCPUFrequency = 0;
        for (int i = 0; i < cpuFrequencies.count(); i++)
        {
            if (cpuFrequencies.at(i) > maximumCPUFrequency)
            {
                maximumCPUFrequency = cpuFrequencies.at(i);
            }
        }
        
        if (maximumCPUFrequency < MinimumCoreSpeed)
        {
            DiagnosisTestProblem problem;
            problem.setState(DiagnosisTestProblem::Error);
            problem.setDescription(tr("The fastest CPU runs at %1 MHz, and the minimum required is %2 MHz").arg(maximumCPUFrequency).arg(MinimumCoreSpeed));
            problem.setSolution(tr("Update computer's hardware"));
            result.addError(problem);
        }
    }

    
    QString openGLVersion = getGPUOpenGLVersion(system);
    if (compareVersions(openGLVersion, MinimumGPUOpenGLVersion) == SystemRequirementsTest::Older)
    {
        DiagnosisTestProblem problem;
        problem.setState(DiagnosisTestProblem::Error);
        problem.setDescription(tr("Current OpenGL version is %1, and the minimum required is %2").arg(openGLVersion).arg(MinimumGPUOpenGLVersion));
        
        problem.setSolution(tr("Update your graphics card driver"));
        result.addError(problem);
    }

    
    QStringList openGLExtensions = getGPUOpenGLCompatibilities(system);
    QStringList unsupportedOpenGLExtensions;
    for (int i = 0; i < MinimumGPUOpenGLExtensions.count(); i++)
    {
        if (!openGLExtensions.contains(MinimumGPUOpenGLExtensions.at(i)))
        {
            unsupportedOpenGLExtensions << MinimumGPUOpenGLExtensions.at(i);
        }
    }
    if (!unsupportedOpenGLExtensions.empty())
    {
        DiagnosisTestProblem problem;
        problem.setState(DiagnosisTestProblem::Error);
        problem.setDescription(tr("Current OpenGL version does not support these extensions: %1").arg(unsupportedOpenGLExtensions.join(", ")));
        problem.setSolution(tr("Update your graphics card driver"));
        result.addError(problem);
    }

    
    QList<unsigned int> gpuRAM = getGPURAM(system);
    QStringList gpuModel = getGPUModel(system);
    for (int i = 0; i < gpuRAM.count(); i++)
    {
        if (gpuRAM.at(i) < MinimumGPURAM)
        {
            DiagnosisTestProblem problem;
            problem.setState(DiagnosisTestProblem::Error);
            problem.setDescription(tr("The graphics card %1 has %2 MB of RAM, and the minimum required is %3 MB").arg(gpuModel.at(i)).arg(gpuRAM.at(i)).arg(MinimumGPURAM));
            problem.setSolution(tr("Change the graphics card"));
            result.addError(problem);
        }
    }
    
    
    if (getHardDiskFreeSpace(system, whichHardDisk) < MinimumDiskSpace)
    {
        DiagnosisTestProblem problem;
        problem.setState(DiagnosisTestProblem::Error);
        problem.setDescription(tr("There is not enough disk space to run %1 properly").arg(ApplicationNameString));
        problem.setSolution(tr("Free some space in the hard disk"));
        result.addError(problem);
    }

    
    if (requirements->doesOperatingSystemNeedToBe64BitArchitecutre() && !isOperatingSystem64BitArchitecture(system))
    {
        DiagnosisTestProblem problem;
        problem.setState(DiagnosisTestProblem::Error);
        problem.setDescription(tr("Operating system is not 64-bit"));
        problem.setSolution(tr("Update operating system to a 64-bit version"));
        result.addError(problem);
    }

    
    QString version;
    QString servicePack;
    switch (getOperatingSystem(system))
    {
        case SystemInformation::OSWindows:
            
            version = getOperatingSystemVersion(system);
            if (compareVersions(version, MinimumOSVersion) == SystemRequirementsTest::Older)
            {
                DiagnosisTestProblem problem;
                problem.setState(DiagnosisTestProblem::Error);
                problem.setDescription(tr("Current operating system version is %1, and the minimum required is %2").arg(version).arg(MinimumOSVersion));
                problem.setSolution(tr("Update operating system to a newer version"));
                result.addError(problem);
            }
            
            if (version.split(".").at(0).toInt() == 5)
            {
                servicePack = getOperatingSystemServicePackVersion(system);
                unsigned int minimumServicePackVersion;
                if (isOperatingSystem64BitArchitecture(system))
                {
                    minimumServicePackVersion = requirements->getMinimum64bitOperatingSystemServicePackVersion();
                }
                else
                {
                    minimumServicePackVersion = requirements->getMinimum32bitOperatingSystemServicePackVersion();
                }
                
                if (servicePack.right(servicePack.count() - 13).toUInt() < minimumServicePackVersion)
                {
                    DiagnosisTestProblem problem;
                    problem.setState(DiagnosisTestProblem::Error);
                    problem.setDescription(tr("Current Service Pack version is %1, and the minimum required is Service Pack %2").arg(servicePack).arg(minimumServicePackVersion));
                    problem.setSolution(tr("Install a newer Service Pack"));
                    result.addError(problem);
                }
            }
            break;
        case SystemInformation::OSLinux:
            version = getOperatingSystemVersion(system);
            break;
        case SystemInformation::OSMac:
            version = getOperatingSystemVersion(system);
            break;
        default:
            break;
    }

    
    unsigned int RAMTotalAmount = getRAMTotalAmount(system);
    if (RAMTotalAmount < MinimumRAM)
    {
        DiagnosisTestProblem problem;
        problem.setState(DiagnosisTestProblem::Error);
        problem.setDescription(tr("The total amount of RAM memory is %1 MB, and the minimum required is %2 MB").arg(RAMTotalAmount).arg(MinimumRAM));
        problem.setSolution(tr("Upgrade computer's RAM memory"));
        result.addError(problem);
    }

    
    QList<QSize> resolutions = getScreenResolutions(system);
    QStringList screensInWhichDicomViewerWontFit;
    bool DicomViewerWillFitInOneScreen = false;
    for (int i = 0; i < resolutions.count(); i++)
    {
        if (resolutions.at(i).width() < (int)MinimumScreenWidth)
        {
            
            screensInWhichDicomViewerWontFit << QString::number(i + 1);
        }
        else
        {
            DicomViewerWillFitInOneScreen = true;
        }
    }

    if (DicomViewerWillFitInOneScreen)
    {
        if (screensInWhichDicomViewerWontFit.count() > 0)
        {
            
            DiagnosisTestProblem problem;
            problem.setState(DiagnosisTestProblem::Warning);
            problem.setDescription(tr("One of the screens is too small. Keep in mind that %1 won't fit in that screen").arg(ApplicationNameString));
            problem.setSolution(tr("Avoid placing %1 on the screen or screens %2, or increase their resolution if possible").arg(ApplicationNameString)
                .arg(screensInWhichDicomViewerWontFit.join(", ")));
            result.addWarning(problem);
        }
        
    }
    else
    {
        
        DiagnosisTestProblem problem;
        problem.setState(DiagnosisTestProblem::Error);
        problem.setSolution(tr("Increase screen resolution"));
        if (resolutions.count() == 1)
        {
            problem.setDescription(tr("The screen is too small to fit %1 application").arg(ApplicationNameString));
        }
        else
        {
            problem.setDescription(tr("The screens are too small to fit %1 application").arg(ApplicationNameString));
        }
        result.addError(problem);
    }

    
    if (requirements->doesOpticalDriveNeedWriteCapabilities() && !doesOpticalDriveHaveWriteCapabilities(system))
    {
        DiagnosisTestProblem problem;
        problem.setState(DiagnosisTestProblem::Warning);
        problem.setDescription(tr("The optical drive does not have burning capabilities"));
        problem.setSolution(tr("Change the optical drive to a CD-RW/DVD-RW"));
        result.addWarning(problem);
    }

    delete system;
    return result;
}

QString SystemRequirementsTest::getDescription() const
{
    return tr("Hardware meets %1's minimum system requirements").arg(ApplicationNameString);
}

SystemRequirementsTest::VersionComparison SystemRequirementsTest::compareVersions(QString version1, QString version2)
{
    
    
    
    QStringList version1List = (version1.split(" ")[0]).split(".");
    QStringList version2List = (version2.split(" ")[0]).split(".");

    int index = 0;
    
    while (index < version1List.count() && index < version2List.count())
    {
        if (version1List.at(index).toInt() < version2List.at(index).toInt())
        {
            return SystemRequirementsTest::Older;
        }
        else if (version1List.at(index).toInt() > version2List.at(index).toInt())
        {
            return SystemRequirementsTest::Newer;
        }
        index++;
    }

    
    if (version1List.count() < version2List.count())
    {
        return SystemRequirementsTest::Older;
    }
    else if (version1List.count() > version2List.count())
    {
        return SystemRequirementsTest::Newer;
    }

    return SystemRequirementsTest::Same;
}

unsigned int SystemRequirementsTest::getCPUNumberOfCores(SystemInformation *system)
{
    return system->getCPUNumberOfCores();
}

QList<unsigned int> SystemRequirementsTest::getCPUFrequencies(SystemInformation *system)
{
    return system->getCPUFrequencies();
}

QStringList SystemRequirementsTest::getGPUOpenGLCompatibilities(SystemInformation *system)
{
    return system->getGPUOpenGLCompatibilities();
}

QString SystemRequirementsTest::getGPUOpenGLVersion(SystemInformation *system)
{
    return system->getGPUOpenGLVersion();
}

QList<unsigned int> SystemRequirementsTest::getGPURAM(SystemInformation *system)
{
    return system->getGPURAM();
}

QStringList SystemRequirementsTest::getGPUModel(SystemInformation *system)
{
    return system->getGPUModel();
}

unsigned int SystemRequirementsTest::getHardDiskFreeSpace(SystemInformation *system, const QString &device)
{
    return system->getHardDiskFreeSpace(device);
}

SystemInformation::OperatingSystem SystemRequirementsTest::getOperatingSystem(SystemInformation *system)
{
    return system->getOperatingSystem();
}

QString SystemRequirementsTest::getOperatingSystemVersion(SystemInformation *system)
{
    return system->getOperatingSystemVersion();
}

QString SystemRequirementsTest::getOperatingSystemServicePackVersion(SystemInformation *system)
{
    return system->getOperatingSystemServicePackVersion();
}

bool SystemRequirementsTest::isOperatingSystem64BitArchitecture(SystemInformation *system)
{
    return system->isOperatingSystem64BitArchitecture();
}

unsigned int SystemRequirementsTest::getRAMTotalAmount(SystemInformation *system)
{
    return system->getRAMTotalAmount();
}

QList<QSize> SystemRequirementsTest::getScreenResolutions(SystemInformation *system)
{
    return system->getScreenResolutions();
}

bool SystemRequirementsTest::doesOpticalDriveHaveWriteCapabilities(SystemInformation *system)
{
    return system->doesOpticalDriveHaveWriteCapabilities();
}

SystemRequirements* SystemRequirementsTest::getSystemRequirements()
{
    return new SystemRequirements();
}

}
