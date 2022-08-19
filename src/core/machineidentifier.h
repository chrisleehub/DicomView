#ifndef MACHINEIDENTIFIER_H
#define MACHINEIDENTIFIER_H

#include <QString>

namespace dview {

class MachineIdentifier {
public:
    MachineIdentifier();

    
    QString getMachineID();
    
    QString getGroupID();

private:
    
    QString encryptBase64Url(const QString &url);
    
    virtual QString getMACAddress();
    
    virtual QString getDomain();

};

}

#endif 
