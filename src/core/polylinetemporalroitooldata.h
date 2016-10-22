#ifndef DVIEWPOLYLINETEMPORALROITOOLDATA_H
#define DVIEWPOLYLINETEMPORALROITOOLDATA_H

#include "tooldata.h"

#include <QVector>

namespace dview {

class PolylineTemporalROIToolData : public ToolData {
Q_OBJECT
public:
    PolylineTemporalROIToolData(QObject *parent = 0);
    ~PolylineTemporalROIToolData();

    
    void setTemporalData(const int dims[4], const QVector<double> &data);
    bool temporalImageHasBeenDefined() const { return m_temporalImageHasBeenDefined; }

    
    int getTemporalSize(int dim) const;
    
    double getTemporalValue(int i0, int i1, int i2, int i3) const;

    void setMeanVector(QVector<double> m);
    QVector<double> getMeanVector()
    {
        return m_mean;
    }

signals:
    void dataChanged();

private:
    QVector<double> m_mean;
    QVector<double> m_temporalData;
    int m_temporalDims[4];
    bool m_temporalImageHasBeenDefined;
};

}

#endif
