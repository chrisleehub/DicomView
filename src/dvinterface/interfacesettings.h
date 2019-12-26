#ifndef DVIEWINTERFACESETTINGS_H
#define DVIEWINTERFACESETTINGS_H

#include "defaultsettings.h"

namespace dview {

class InterfaceSettings : public DefaultSettings {
public:
    InterfaceSettings();
    ~InterfaceSettings();

    void init();

    
    static const QString OpenFileLastPath;
    static const QString OpenDirectoryLastPath;
    static const QString OpenFileLastFileExtension;
    static const QString ApplicationMainWindowGeometry;
    
    static const QString AllowMultipleInstancesPerExtension;

    
    static const QString DefaultImageExtension;
    static const QString DefaultEncapsulatedDocumentExtension;

    static const QString DontShowMedicalDeviceInformationDialog;
};

} 

#endif
