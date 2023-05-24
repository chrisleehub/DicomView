#include "thumbnailcreator.h"

#include <QObject>
#include <QImage>
#include <QIcon>
#include <QPixmap>
#include <QString>
#include <QPainter>

#include "series.h"
#include "image.h"
#include "logging.h"
#include "dicomtagreader.h"

#include <dcmimage.h>
#include <ofbmanip.h>
#include <dcdatset.h>

#include <diregist.h>

namespace dview {

const QString PreviewNotAvailableText(QObject::tr("Preview image not available"));

QImage ThumbnailCreator::getThumbnail(const Series *series, int resolution)
{
    QImage thumbnail;

    if (series->getModality() == "KO")
    {
        thumbnail = createIconThumbnail(":/images/icons/mime-ko.svg", resolution);
    }
    else if (series->getModality() == "PR")
    {
        thumbnail = createIconThumbnail(":/images/icons/mime-ps.svg", resolution);
    }
    else if (series->getModality() == "SR" || (!series->hasImages() && series->hasEncapsulatedDocuments()))
    {
        thumbnail = createIconThumbnail(":/images/icons/mime-sr.svg", resolution);
    }
    else
    {
        int numberOfImages = series->getImages().size();
        if (numberOfImages > 0)
        {
            thumbnail = createImageThumbnail(series->getImages()[numberOfImages / 2]->getPath(), resolution);
        }
        else
        {
            thumbnail = createIconThumbnail(":/images/icons/mime-unknown.svg", resolution);

            
            
        }
    }

    return thumbnail;
}

QImage ThumbnailCreator::getThumbnail(const Image *image, int resolution)
{
    return createImageThumbnail(image->getPath(), resolution);
}

QImage ThumbnailCreator::getThumbnail(const DICOMTagReader *reader, int resolution)
{
    return createThumbnail(reader, resolution);
}

QImage ThumbnailCreator::makeEmptyThumbnailWithCustomText(const QString &text, int resolution)
{
    QImage thumbnail;

    thumbnail = QImage(resolution, resolution, QImage::Format_RGB32);
    thumbnail.fill(Qt::black);

    QPainter painter(&thumbnail);
    painter.setPen(Qt::white);
    painter.drawText(0, 0, resolution, resolution, Qt::AlignCenter | Qt::TextWordWrap, text);

    return thumbnail;
}

QImage ThumbnailCreator::createImageThumbnail(const QString &imageFileName, int resolution)
{
    DICOMTagReader reader(imageFileName);
    return createThumbnail(&reader, resolution);
}

QImage ThumbnailCreator::createIconThumbnail(const QString &iconFileName, int resolution)
{
    QImage thumbnail;
    QIcon icon = QIcon(iconFileName);
    thumbnail = icon.pixmap(resolution).toImage();
    return thumbnail;
}

QImage ThumbnailCreator::createThumbnail(const DICOMTagReader *reader, int resolution)
{
    QImage thumbnail;

    if (isSuitableForThumbnailCreation(reader))
    {
        try
        {
            
            
            DicomImage *dicomImage = new DicomImage(reader->getDcmDataset(), reader->getDcmDataset()->getOriginalXfer(), CIF_UsePartialAccessToPixelData, 0, 1);
            thumbnail = createThumbnail(dicomImage, resolution);

            
            if (dicomImage)
            {
                delete dicomImage;
            }
        }
        catch (std::bad_alloc &e)
        {
            ERROR_LOG(QString("No s'ha pogut generar el thumbnail per falta de memòria: %1").arg(e.what()));
            thumbnail = makeEmptyThumbnailWithCustomText(PreviewNotAvailableText);
        }
    }
    else
    {
        
        thumbnail = makeEmptyThumbnailWithCustomText(PreviewNotAvailableText);
    }

    return thumbnail;
}

QImage ThumbnailCreator::createThumbnail(DicomImage *dicomImage, int resolution)
{
    QImage thumbnail;
    bool ok = false;

    if (dicomImage == NULL)
    {
        ok = false;
        DEBUG_LOG("Memòria insuficient per carregar l'imatge DICOM al fer el thumbnail o punter nul");
    }
    else if (dicomImage->getStatus() == EIS_Normal)
    {
        dicomImage->hideAllOverlays();
        dicomImage->setMinMaxWindow(1);
        
        DicomImage *scaledImage;
        
        unsigned long width, height;
        if (dicomImage->getWidth() < dicomImage->getHeight())
        {
            width = 0;
            height = resolution;
        }
        else
        {
            width = resolution;
            height = 0;
        }
        scaledImage = dicomImage->createScaledImage(width, height, 1, 1);
        if (scaledImage == NULL)
        {
            ok = false;
            DEBUG_LOG("La imatge escalada s'ha retornat com a nul");
        }
        else if (scaledImage->getStatus() == EIS_Normal)
        {
            QPixmap pixmap = convertToQPixmap(scaledImage);
            if (pixmap.isNull())
            {
                DEBUG_LOG("No s'ha pogut convertir la DicomImage a QImage. Es crea un thumbnail de Preview not available.");
                ok = false;
            }
            else
            {
                
                pixmap = pixmap.scaled(resolution,resolution, Qt::AspectRatioMode::KeepAspectRatioByExpanding, Qt::TransformationMode::SmoothTransformation);

                
                int width = pixmap.width();
                int height = pixmap.height();
                if (width > height) 
                {
                    pixmap = pixmap.copy((width-resolution) / 2, 0, height, height);
                }
                else if (height > width) 
                {
                    pixmap = pixmap.copy(0, (height-resolution) / 2, width, width);
                }
                else
                {
                    
                }

                thumbnail = pixmap.toImage();
                ok = true;
            }

            
            delete scaledImage;
        }
        else
        {
            ok = false;
            DEBUG_LOG(QString("La imatge escalada té errors. Error: %1 ").arg(DicomImage::getString(scaledImage->getStatus())));
        }
    }
    else
    {
        ok = false;
        DEBUG_LOG(QString("Error en carregar la DicomImage. Error: %1 ").arg(DicomImage::getString(dicomImage->getStatus())));
    }

    
    if (!ok)
    {
        thumbnail = makeEmptyThumbnailWithCustomText(PreviewNotAvailableText);
    }

    return thumbnail;
}

bool ThumbnailCreator::isSuitableForThumbnailCreation(const DICOMTagReader *reader) const
{
    if (!reader)
    {
        DEBUG_LOG("El DICOMTagReader donat és NUL!");
        return false;
    }

    if (!reader->getDcmDataset())
    {
        DEBUG_LOG("El DICOMTagReader no té cap DcmDataset assignat, no podem generar el thumbnail.");
        return false;
    }

    return true;
}

QPixmap ThumbnailCreator::convertToQPixmap(DicomImage *dicomImage)
{
    Q_ASSERT(dicomImage);

    
    

    int bytesPerComponent;
    QString imageFormat;
    QString imageHeader;
    if (dicomImage->isMonochrome())
    {
        imageHeader = "P5";
        bytesPerComponent = 1;
        imageFormat = "PGM";
    }
    else
    {
        imageHeader = "P6";
        bytesPerComponent = 3;
        imageFormat = "PPM";
    }

    
    const int width = (int)(dicomImage->getWidth());
    const int height = (int)(dicomImage->getHeight());
    imageHeader += QString("\n%1 %2\n255\n").arg(width).arg(height);

    
    QPixmap thumbnail;
    
    const int offset = imageHeader.size();
    const unsigned int length = (width * height) * bytesPerComponent + offset;
    Uint8 *buffer = new Uint8[length];
    if (buffer != NULL)
    {
        
        OFBitmanipTemplate<Uint8>::copyMem((const Uint8*)imageHeader.toLatin1().data(), buffer, offset);
        if (dicomImage->getOutputData((void*)(buffer + offset), length, 8))
        {
            if (!thumbnail.loadFromData((const unsigned char*)buffer, length, imageFormat.toLatin1()))
            {
                DEBUG_LOG("La càrrega del buffer al thumbnail ha fallat :(");
            }
        }
        
        delete[] buffer;
    }
    else
    {
        DEBUG_LOG("Memòria insuficient per crear el buffer del thumbnail!");
    }

    return thumbnail;
}

};
