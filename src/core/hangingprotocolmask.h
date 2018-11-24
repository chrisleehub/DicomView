#ifndef DVIEWHANGINGPROTOCOLMASK_H
#define DVIEWHANGINGPROTOCOLMASK_H

#include <QStringList>

namespace dview {

class HangingProtocolMask {

public:
    HangingProtocolMask();

    ~HangingProtocolMask();

    
    void setProtocolsList(const QStringList &protocols);

    
    QStringList getProtocolList() const;

private:
    QStringList m_protocolsList;
};

}

#endif
