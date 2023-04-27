#include "polylinetemporalroitooldata.h"
#include "logging.h"

namespace dview {

PolylineTemporalROIToolData::PolylineTemporalROIToolData(QObject *parent)
 : ToolData(parent)
{
    m_temporalImageHasBeenDefined = false;
    m_temporalDims[0] = m_temporalDims[1] = m_temporalDims[2] = m_temporalDims[3] = 0;
}

PolylineTemporalROIToolData::~PolylineTemporalROIToolData()
{
}

void PolylineTemporalROIToolData::setTemporalData(const int dims[4], const QVector<double> &data)
{
    m_temporalDims[0] = dims[0];
    m_temporalDims[1] = dims[1];
    m_temporalDims[2] = dims[2];
    m_temporalDims[3] = dims[3];
    m_temporalData = data;
    m_temporalImageHasBeenDefined = true;
}

int PolylineTemporalROIToolData::getTemporalSize(int dim) const
{
    if (dim >= 0 && dim < 4)
        return m_temporalDims[dim];
    return 0;
}

double PolylineTemporalROIToolData::getTemporalValue(int i0, int i1, int i2, int i3) const
{
    int idx = i0 + m_temporalDims[0] * (i1 + m_temporalDims[1] * (i2 + m_temporalDims[2] * i3));
    if (idx >= 0 && idx < m_temporalData.size())
        return m_temporalData[idx];
    return 0.0;
}

void PolylineTemporalROIToolData::setMeanVector(QVector<double> m)
{
    m_mean = m;
    emit dataChanged();
}

}
