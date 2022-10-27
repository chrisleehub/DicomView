#ifndef DVIEWAPPLICATIONVERSIONTEST_H
#define DVIEWAPPLICATIONVERSIONTEST_H

#include "diagnosistest.h"
#include "diagnosistestresult.h"
#include "diagnosistestfactoryregister.h"

#include <QObject>

namespace dview {

class ApplicationVersionTest : public DiagnosisTest {
Q_OBJECT
public:
    
    ApplicationVersionTest(QObject *parent = 0);
    
    ~ApplicationVersionTest();
    
    
    
    DiagnosisTestResult run();
    
    QString getDescription() const override;

signals:
    void startCheckForUpdates();

protected:
    virtual void onlineCheck();

protected:
    bool m_onlineCheckOk;
    bool m_newVersionAvailable;
    QString m_olineCheckerErrorDescription;
};

static DiagnosisTestFactoryRegister<ApplicationVersionTest> registerApplicationVersionTest("ApplicationVersionTest");

}

#endif
