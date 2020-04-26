#ifndef DVIEWTEMPORALDIMENSIONFILLERSTEP_H
#define DVIEWTEMPORALDIMENSIONFILLERSTEP_H

#include "patientfillerstep.h"
#include <QHash>
#include <QString>

namespace dview {

class Patient;
class Series;
class Image;

 
                                                                                                                                                         
   
class TemporalDimensionFillerStep : public PatientFillerStep {
public:
    TemporalDimensionFillerStep();

    ~TemporalDimensionFillerStep();

    bool fillIndividually();

    void postProcessing();

protected:
    struct VolumeInfo
    {
        int numberOfPhases;
        int numberOfImages;
        bool isCTLocalizer;
        QString firstImagePosition;
        QString firstAcquisitionNumber;
        bool multipleAcquisitionNumber;
        
        
        
        QHash<QString, int> phasesPerPositionHash;
    };

    
    
    QHash<Series*, QHash<int, VolumeInfo*>*> TemporalDimensionInternalInfo;
};

}

#endif
