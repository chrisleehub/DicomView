#ifndef DVIEWROIDATA_H
#define DVIEWROIDATA_H

#include "voxel.h"

#include <QString>

namespace dview {

 
                                                                               
                                                                          
                                                                                           
  
class ROIData {
public:
    ROIData();
    ~ROIData();

    
    void clear();
    
    
    void addVoxel(const Voxel &voxel);

    
    double getMean();
    double getStandardDeviation();
    double getMaximum();
    double getSum();

    
    void setUnits(const QString &units);
    QString getUnits() const;

    
    void setModality(const QString &modality);
    QString getModality() const;

private:
    
    void computeStatistics();

    
    void computeMean();

    
    void computeStandardDeviation();

    
    void computeMaximum();

    
    void computeSum();

private:
    
    QVector<Voxel> m_voxels;
    
    
    double m_mean;
    double m_standardDeviation;
    double m_maximum;
    double m_sum;

    
    bool m_statisticsAreOutdated;
    
    
    QString m_units;
    QString m_modality;
};

} 

#endif
