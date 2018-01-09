#ifndef DVIEWPORTINUSETEST_H
#define DVIEWPORTINUSETEST_H

#include "diagnosistest.h"
#include "diagnosistestresult.h"
#include "diagnosistestfactoryregister.h"

namespace dview {

class PortInUse;

class PortInUseTest : public DiagnosisTest {
Q_OBJECT
public:
    virtual ~PortInUseTest();

    DiagnosisTestResult run();

    
    virtual QString getDescription() const override;

protected:
    PortInUseTest(QObject *parent = 0);
    virtual PortInUse* createPortInUse();
    virtual void checkIfPortIsInUse(PortInUse *portInUse);

protected:
    
    int m_port;
};

} 

#endif
