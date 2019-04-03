#include "volumefillerstep.h"

#include "image.h"
#include "patientfillerinput.h"
#include "series.h"
#include "thumbnailcreator.h"

#include <QFileInfo>

namespace dview {

VolumeFillerStep::VolumeFillerStep(bool dontCreateThumbnails)
    : m_dontCreateThumbnails(dontCreateThumbnails)
{
}

bool VolumeFillerStep::fillIndividually()
{
    QList<Image*> currentImages = m_input->getCurrentImages();
    int numberOfFrames = currentImages.size();

    if (numberOfFrames == 0)
    {
        return false;
    }

    Image *image = currentImages.first();
    int volumeNumber = m_input->getCurrentVolumeNumber();
    bool mustCreateThumbnail = false;
    Series *series = m_input->getCurrentSeries();
    ImageProperties imageProperties(image);

    if (numberOfFrames > 1)
    {
        
        imageProperties.multiframe = true;

        if (m_imagesProperties.contains(series) && !m_imagesProperties[series].isEmpty())
        {
            
            volumeNumber = m_imagesProperties[series].lastKey() + 1;
        }
        

        m_imagesProperties[series][volumeNumber] = imageProperties;
        mustCreateThumbnail = true;
    }
    else if (m_imagesProperties.contains(series) && m_imagesProperties[series].contains(volumeNumber))
    {
        
        
        if (m_imagesProperties[series][volumeNumber] != imageProperties)
        {
            
            bool found = false;
            foreach (int number, m_imagesProperties[series].keys())
            {
                if (m_imagesProperties[series][number] == imageProperties)
                {
                    
                    found = true;
                    volumeNumber = number;
                    break;
                }
            }

            if (!found)
            {
                
                volumeNumber = m_imagesProperties[series].lastKey() + 1;
                m_imagesProperties[series][volumeNumber] = imageProperties;
                mustCreateThumbnail = true;
            }
        }
        
    }
    else
    {
        
        m_imagesProperties[series][volumeNumber] = imageProperties;
        mustCreateThumbnail = true;
    }

    m_input->setCurrentVolumeNumber(volumeNumber);

    for (int i = 0; i < numberOfFrames; i++)
    {
        image = currentImages.at(i);
        image->setVolumeNumberInSeries(volumeNumber);
    }

    if (!m_dontCreateThumbnails && mustCreateThumbnail)
    {
        saveThumbnail(currentImages.first());
    }

    return true;
}

void VolumeFillerStep::saveThumbnail(const Image *image)
{
    int volumeNumber = m_input->getCurrentVolumeNumber();
    QString thumbnailPath = QFileInfo(image->getPath()).absolutePath();

    ThumbnailCreator thumbnailCreator;
    QImage thumbnail = thumbnailCreator.getThumbnail(image);
    thumbnail.save(QString("%1/thumbnail%2.png").arg(thumbnailPath).arg(volumeNumber), "PNG");

    
    if (volumeNumber == 1)
    {
        thumbnail.save(QString("%1/thumbnail.png").arg(thumbnailPath), "PNG");
    }
}

VolumeFillerStep::ImageProperties::ImageProperties(const Image *image)
    : multiframe(false), rows(image->getRows()), columns(image->getColumns()), photometricInterpretation(image->getPhotometricInterpretation()),
      pixelSpacing(image->getPreferredPixelSpacing())
{
}

bool VolumeFillerStep::ImageProperties::operator==(const ImageProperties &that) const
{
    
    return !this->multiframe && !that.multiframe && this->rows == that.rows && this->columns == that.columns
            && this->photometricInterpretation == that.photometricInterpretation && this->pixelSpacing.isEqual(that.pixelSpacing);
}

bool VolumeFillerStep::ImageProperties::operator!=(const ImageProperties &that) const
{
    return !(*this == that);
}

} 
