#include "risrequestsportinusetest.h"
#include "inputoutputsettings.h"

namespace dview {

RISRequestsPortInUseTest::RISRequestsPortInUseTest(QObject *parent)
 : PortInUseTest(parent)
{
    m_port = Settings().getValue(InputOutputSettings::RISRequestsPort).toInt();
}

RISRequestsPortInUseTest::~RISRequestsPortInUseTest()
{
}

QString RISRequestsPortInUseTest::getDescription()
{
    return tr("RIS request port is available");
}

} 
