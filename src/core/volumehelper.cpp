#include "volumehelper.h"

#include "image.h"
#include "patient.h"
#include "volume.h"

namespace dview {

bool VolumeHelper::isPrimaryCT(Volume *volume)
{
    if (!volume)
    {
        return false;
    }

    Image *firstImage = volume->getImage(0);
    if (!firstImage)
    {
        return false;
    }

    return volume->getModality() == "CT" && firstImage->getImageType().contains("PRIMARY");
}

bool VolumeHelper::isPrimaryPET(Volume *volume)
{
    if (!volume)
    {
        return false;
    }

    Image *firstImage = volume->getImage(0);
    if (!firstImage)
    {
        return false;
    }
    
    return volume->getModality() == "PT" && firstImage->getImageType().contains("PRIMARY");
}

bool VolumeHelper::isPrimaryNM(Volume *volume)
{
    if (!volume)
    {
        return false;
    }

    Image *firstImage = volume->getImage(0);
    if (!firstImage)
    {
        return false;
    }

    return (volume->getModality() == "NM" && firstImage->getImageType().contains("PRIMARY"));
}

void VolumeHelper::generatePatientVolumes(Patient *patient)
{
    foreach (Study *study, patient->getStudies())
    {
        foreach (Series *series, study->getViewableSeries())
        {
            using VolumeNumber = int;
            QMap<VolumeNumber, QList<Image*>> volumesImages;    

            foreach (Image *image, series->getImages())
            {
                VolumeNumber volumeNumber = image->getVolumeNumberInSeries();
                volumesImages[volumeNumber].append(image);  
            }

            foreach (auto imageList, volumesImages)
            {
                
                

                Q_ASSERT(!imageList.isEmpty());
                Q_ASSERT(imageList[0]->getPhaseNumber() == 0);

                int i = 1;

                while (i < imageList.size() && imageList[i]->getPhaseNumber() > 0)
                {
                    i++;
                }

                int numberOfPhases = i;
                int numberOfSlicesPerPhase = imageList.size() / numberOfPhases;

                Volume *volume = new Volume();
                volume->setImages(imageList);
                volume->setNumberOfPhases(numberOfPhases);
                volume->setNumberOfSlicesPerPhase(numberOfSlicesPerPhase);
                volume->setThumbnail(imageList.at(imageList.count() / 2)->getThumbnail(true));
                series->addVolume(volume);
            }
        }
    }

    DEBUG_LOG(QString("Patient:\n%1").arg(patient->toString()));
}

} 
