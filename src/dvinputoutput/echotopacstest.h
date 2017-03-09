#ifndef DVIEWECHOTOPACSTEST_H
#define DVIEWECHOTOPACSTEST_H

#include "diagnosistest.h"
#include "diagnosistestresult.h"
#include "diagnosistestfactoryregister.h"
#include "pacsdevice.h"
#include "echotopacs.h"

namespace dview {

class EchoToPACSTest : public DiagnosisTest {
Q_OBJECT
public:
    EchoToPACSTest(QObject *parent = 0);
    ~EchoToPACSTest();

    DiagnosisTestResult run();

    
    QString getDescription() const override;

protected:
    virtual QList<PacsDevice> getPacsDeviceList();
    virtual EchoToPACS::EchoRequestStatus echo(const PacsDevice &pacs);
};

static DiagnosisTestFactoryRegister<EchoToPACSTest> registerEchoToPACSTest("EchoToPACSTest");

} 

#endif
