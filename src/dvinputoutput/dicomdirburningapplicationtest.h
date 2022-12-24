#ifndef DVIEWDICOMDIRBURNINGAPPLICATIONTEST_H
#define DVIEWDICOMDIRBURNINGAPPLICATIONTEST_H

#include "diagnosistest.h"
#include "diagnosistestresult.h"
#include "diagnosistestfactoryregister.h"

class QString;

namespace dview {

class DICOMDIRBurningApplicationTest : public DiagnosisTest {
Q_OBJECT
public:
    DICOMDIRBurningApplicationTest(QObject *parent = 0);
    ~DICOMDIRBurningApplicationTest();

    DiagnosisTestResult run();

    
    QString getDescription() const override;

protected:
    virtual bool burningApplicationIsDefined(const QString &burningApplication);
    virtual bool burningApplicationIsInstalled(const QString &file);
};

static DiagnosisTestFactoryRegister<DICOMDIRBurningApplicationTest> registerDICOMDIRBurningApplicationTest("DICOMDIRBurningApplicationTest");

} 

#endif
