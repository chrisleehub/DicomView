#ifndef DVIEWOPTIMALVIEWERSGRIDESTIMATOR_H
#define DVIEWOPTIMALVIEWERSGRIDESTIMATOR_H

#include <QPair>
#include <QMap>

namespace dview {

 
                                                                                                      
                                                                              
                                                                                                                        
                             
   
class OptimalViewersGridEstimator {
public:
    OptimalViewersGridEstimator();
    ~OptimalViewersGridEstimator();

    
    QPair<int, int> getOptimalGrid(int minimumCells);

private:
    
    QMap<int, QPair<int, int> > m_gridsMap;

    
    int m_maximumNumberOfViewers;
};

} 

#endif
