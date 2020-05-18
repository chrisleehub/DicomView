#include "q2dviewersettings.h"

namespace dview {


const QString Q2DViewerSettings::KeyPrefix("DicomViewer-App-2DViewer/");
const QString Q2DViewerSettings::UserProfile(KeyPrefix + "profile");

Q2DViewerSettings::Q2DViewerSettings()
{
}

Q2DViewerSettings::~Q2DViewerSettings()
{
}

void Q2DViewerSettings::init()
{
}

} 
