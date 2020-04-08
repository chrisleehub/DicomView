#ifndef DVIEWMODALITYSYNCCRITERION_H
#define DVIEWMODALITYSYNCCRITERION_H

#include "synccriterion.h"

class QStringList;

namespace dview {

class Q2DViewer;

 
                                                       
                                                                     
                                                                                             
                                                          
  
class ModalitySyncCriterion : public SyncCriterion {
public:
    ModalitySyncCriterion();
    ~ModalitySyncCriterion();

protected:
    bool criterionIsMet(QViewer *viewer1, QViewer *viewer2);

private:
    
    QStringList getModalities(Q2DViewer *viewer) const;

    
    bool isFusionCase(const QStringList &modalities1, const QStringList &modalities2) const;
};

} 

#endif
