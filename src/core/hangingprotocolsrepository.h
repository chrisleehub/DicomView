// note: reviewed
﻿#ifndef DVIEWHANGINGPROTOCOLSREPOSITORY_H
#define DVIEWHANGINGPROTOCOLSREPOSITORY_H

#include "repository.h"
#include "hangingprotocol.h"
#include "identifier.h"
#include <QObject>

namespace dview {

class HangingProtocolsRepository : public Repository<HangingProtocol> {
Q_OBJECT

public:
     
    static HangingProtocolsRepository* getRepository()
    {
        static HangingProtocolsRepository repository;
        return &repository;
    }

    ~HangingProtocolsRepository();

private:
    HangingProtocolsRepository();

};

}

#endif
