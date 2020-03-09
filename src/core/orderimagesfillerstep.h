#ifndef DVIEWORDERIMAGESFILLERSTEP_H
#define DVIEWORDERIMAGESFILLERSTEP_H

#include "patientfillerstep.h"

#include <QHash>
#include <QMap>

namespace dview {

class Image;
class ImageOrientation;

 
                                                                           
  
                                                                                                                                                               
                                   
  
                                                                                                                                                             
                                                                                                                                                                
                                                                                                                                                     
                                                                                          
  
                                                
  
class OrderImagesFillerStep : public PatientFillerStep
{
public:
    OrderImagesFillerStep();
    ~OrderImagesFillerStep() override;

    bool fillIndividually() override;
    void postProcessing() override;

    
    bool canBeSpatiallySorted(Series *series, int volume) const;

    
    
    static bool lesserSpatialPosition(const Image *image1, const Image *image2);

    
    
    static bool lesserAbstractValues(const Image *image1, const Image *image2);

    
    
    
    
    static void autodetectStacksAndSort(QList<Image*> &images);

private:
    
    static void spatialSort(QList<Image*> &images, bool severalOrientations);

    
    static void basicSort(QList<Image*> &images);

private:
     
                                                                                        
      
                                                                             
      
    struct SampleImagePerPosition : public QHash<QString, Image*>
    {
        
        static QString hashKey(const Image *image);
        
        void add(Image *image);
    };

    
    QHash<Series*, QHash<int, SampleImagePerPosition>> m_sampleImagePerPositionPerVolume;
    
    QHash<Series*, QMap<int, QList<Image*>>> m_imagesPerVolume;
    
    QHash<Series*, QMap<int, QSet<ImageOrientation>>> m_orientationsPerVolume;

};

}

#endif
