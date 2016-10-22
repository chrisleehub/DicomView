#ifndef DVIEWQ3DVIEWEREXTENSIONSETTINGS_H
#define DVIEWQ3DVIEWEREXTENSIONSETTINGS_H

#include "defaultsettings.h"

namespace dview {

class Q3DViewerExtensionSettings : public DefaultSettings {
public:
    Q3DViewerExtensionSettings();
    ~Q3DViewerExtensionSettings();

    void init();

    
    static const QString CustomClutsDirPath;
};

} 

#endif
