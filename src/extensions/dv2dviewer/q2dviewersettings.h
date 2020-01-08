#ifndef DVIEWQ2DVIEWERSETTINGS_H
#define DVIEWQ2DVIEWERSETTINGS_H

#include "defaultsettings.h"

namespace dview {

class Q2DViewerSettings : public DefaultSettings {
public:
    Q2DViewerSettings();
    ~Q2DViewerSettings();

    void init();

    
    static const QString KeyPrefix;
    static const QString UserProfile;
};

} 

#endif
