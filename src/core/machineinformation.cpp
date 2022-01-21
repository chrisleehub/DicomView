#include "machineinformation.h"

#include <QNetworkInterface>
#include <QProcessEnvironment>

namespace dview {

MachineInformation::MachineInformation()
{
}

QString MachineInformation::getMACAddress()
{
    QString macAdress;
    
    bool found = false;
    int index = 0;
    QList<QNetworkInterface> allInterfaces = QNetworkInterface::allInterfaces();
    while (!found && index < allInterfaces.count())
    {
        QNetworkInterface inter = allInterfaces[index++];

        bool isMainInterface = false;
#ifdef WIN32
        isMainInterface = inter.humanReadableName().contains("local");
#else
        isMainInterface = inter.humanReadableName().contains("eth");
#endif
        QNetworkInterface::InterfaceFlags f = inter.flags();
        bool flagsOk = f.testFlag(QNetworkInterface::IsUp) && f.testFlag(QNetworkInterface::IsRunning) && !f.testFlag(QNetworkInterface::IsLoopBack);

        if (isMainInterface && inter.isValid() && flagsOk)
        {
            macAdress += inter.hardwareAddress();
            found = true;
        }
    }

    
    if (macAdress == "")
    {
        found = false;
        index = 0;
        while (!found && index < allInterfaces.count())
        {
            QNetworkInterface interface = allInterfaces[index++];

            QNetworkInterface::InterfaceFlags flags = interface.flags();
            bool flagsOk = flags.testFlag(QNetworkInterface::IsUp) && flags.testFlag(QNetworkInterface::IsRunning) &&
                           !flags.testFlag(QNetworkInterface::IsLoopBack);

            
            
            if (interface.isValid() && flagsOk && !interface.humanReadableName().toLower().contains("bluetooth"))
            {
                macAdress += interface.hardwareAddress();
                found = true;
            }
        }
    }

    return macAdress;
}

QString MachineInformation::getDomain()
{
    QString domain;
    
#ifdef WIN32
    domain = getSystemEnvironment().value(QString("USERDOMAIN"), QString(""));
#endif
    return domain;
}

QProcessEnvironment MachineInformation::getSystemEnvironment()
{
    return QProcessEnvironment::systemEnvironment();
}

} 
