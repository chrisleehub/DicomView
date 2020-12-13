#ifndef DVIEWRISREQUESTSPORTINUSETEST_H
#define DVIEWRISREQUESTSPORTINUSETEST_H

#include "portinusetest.h"

namespace dview {

class RISRequestsPortInUseTest : public PortInUseTest {
Q_OBJECT
public:
    RISRequestsPortInUseTest(QObject *parent = 0);
    ~RISRequestsPortInUseTest();

    
    QString getDescription();
};

static DiagnosisTestFactoryRegister<RISRequestsPortInUseTest> registerRISRequestsPortInUseTest("RISRequestsPortInUseTest");

} 

#endif
