#include "volumebuilder.h"

namespace dview {

VolumeBuilder::VolumeBuilder()
{
}

VolumeBuilder::~VolumeBuilder()
{
}

void VolumeBuilder::setSeriesDescription(QString description)
{
    m_seriesDescription = description;
}

QString VolumeBuilder::getSeriesDescription() const
{
    return m_seriesDescription;
}
}
