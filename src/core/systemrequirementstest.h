#ifndef DVIEWSYSTEMREQUIREMENTSTEST_H
#define DVIEWSYSTEMREQUIREMENTSTEST_H

#include "diagnosistest.h"
#include "diagnosistestresult.h"
#include "diagnosistestfactoryregister.h"
#include "systeminformation.h"

class QString;
class QSize;

namespace dview {

class SystemRequirements;

 
                                                                                                                                           
 
class SystemRequirementsTest : public DiagnosisTest {
Q_OBJECT
public:
    SystemRequirementsTest(QObject *parent = 0);
    ~SystemRequirementsTest();

    DiagnosisTestResult run();

    
    QString getDescription() const override;

protected:
    enum VersionComparison { Older, Same, Newer };

    
    VersionComparison compareVersions(QString version1, QString version2);

    virtual unsigned int getCPUNumberOfCores(SystemInformation *system);
    virtual QList<unsigned int> getCPUFrequencies(SystemInformation *system);
    virtual QStringList getGPUOpenGLCompatibilities(SystemInformation *system);
    virtual QString getGPUOpenGLVersion(SystemInformation *system);
    virtual QList<unsigned int> getGPURAM(SystemInformation *system);
    virtual QStringList getGPUModel(SystemInformation *system);
    virtual unsigned int getHardDiskFreeSpace(SystemInformation *system, const QString &device);
    virtual SystemInformation::OperatingSystem getOperatingSystem(SystemInformation *system);
    virtual QString getOperatingSystemVersion(SystemInformation *system);
    virtual QString getOperatingSystemServicePackVersion(SystemInformation *system);
    virtual bool isOperatingSystem64BitArchitecture(SystemInformation *system);
    virtual unsigned int getRAMTotalAmount(SystemInformation *system);
    virtual QList<QSize> getScreenResolutions(SystemInformation *system);
    virtual bool doesOpticalDriveHaveWriteCapabilities(SystemInformation *system);

    virtual SystemRequirements* getSystemRequirements();
};

static DiagnosisTestFactoryRegister<SystemRequirementsTest> registerSystemRequirementsTest("SystemRequirementsTest");

}

#endif
