#ifndef DVIEW_VOLUMEFILLERSTEP_H
#define DVIEW_VOLUMEFILLERSTEP_H

#include "patientfillerstep.h"

#include "photometricinterpretation.h"
#include "pixelspacing2d.h"

#include <QHash>

namespace dview {

class Image;

 
                                                                                           
  
                                                  
  
class VolumeFillerStep : public PatientFillerStep
{
public:
    VolumeFillerStep(bool dontCreateThumbnails = false);

    virtual bool fillIndividually() override;

private:
    
    
    
    
    
    void saveThumbnail(const Image *image);

private:
     
                                                                                  
      
    struct ImageProperties
    {
        ImageProperties() = default;    
        ImageProperties(const Image *image);
        bool operator==(const ImageProperties &that) const;
        bool operator!=(const ImageProperties &that) const;

        bool multiframe;
        int rows;
        int columns;
        PhotometricInterpretation photometricInterpretation;
        PixelSpacing2D pixelSpacing;
    };

    
    QHash<Series*, QMap<int, ImageProperties>> m_imagesProperties;
    
    bool m_dontCreateThumbnails;

};

} 

#endif 
