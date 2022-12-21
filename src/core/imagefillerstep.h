#ifndef DVIEWIMAGEFILLERSTEP_H
#define DVIEWIMAGEFILLERSTEP_H

#include "patientfillerstep.h"

#include "dicomtag.h"

namespace dview {

class DICOMSequenceItem;
class DICOMTagReader;
class Image;

 
                                                                                     
  
class ImageFillerStep : public PatientFillerStep {

public:
    ImageFillerStep();
    virtual ~ImageFillerStep();

    virtual bool fillIndividually() override;

private:
    
    void processImage(Image *image, const DICOMTagReader *dicomReader);

    
    
    QList<Image*> processDICOMFile(const DICOMTagReader *dicomReader);

    
    QList<Image*> processEnhancedDICOMFile(const DICOMTagReader *dicomReader);

    
    
    void fillCommonImageInformation(Image *image, const DICOMTagReader *dicomReader);

    
    
    
    void fillFunctionalGroupsInformation(Image *image, DICOMSequenceItem *frameItem);

    
    unsigned short getNumberOfOverlays(const DICOMTagReader *dicomReader);
    
    
    
    
    void computePixelSpacing(Image *image, const DICOMTagReader *dicomReader);

    
    void checkAndSetEstimatedRadiographicMagnificationFactor(Image *image, const DICOMTagReader *dicomReader);

    
    bool isEnhancedImageSOPClass(const QString &sopClassUID);

    
    
    
    
    void validateAndSetSpacingAttribute(Image *image, const QString &spacing, const DICOMTag &tag = DICOMTag(0x0028, 0x0030));

};

}

#endif
