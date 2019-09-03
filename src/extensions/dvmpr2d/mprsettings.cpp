#include "mprsettings.h"

namespace dview {


const QString KeyPrefix("DicomViewer-App-MPR/");
const QString MPRSettings::HorizontalSplitterGeometry(KeyPrefix + "horizontalSplitter");
const QString MPRSettings::VerticalSplitterGeometry(KeyPrefix + "verticalSplitter");

MPRSettings::MPRSettings()
{
}

MPRSettings::~MPRSettings()
{
}

void MPRSettings::init()
{
}

} 
