#include "q3dviewerextensionsettings.h"
#include "settingsregistry.h"

namespace dview {


const QString KeyPrefix("DicomViewer-App-3DTesting/");
const QString Q3DViewerExtensionSettings::CustomClutsDirPath(KeyPrefix + "customClutsDir");

Q3DViewerExtensionSettings::Q3DViewerExtensionSettings()
{
}

Q3DViewerExtensionSettings::~Q3DViewerExtensionSettings()
{
}

void Q3DViewerExtensionSettings::init()
{
}

} 
