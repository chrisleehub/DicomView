#ifndef DVIEWMPRSETTINGS_H
#define DVIEWMPRSETTINGS_H

#include "defaultsettings.h"

namespace dview {

class MPRSettings : public DefaultSettings {
public:
    MPRSettings();
    ~MPRSettings();

    void init();

    
    static const QString HorizontalSplitterGeometry;
    static const QString VerticalSplitterGeometry;
};

} 

#endif
