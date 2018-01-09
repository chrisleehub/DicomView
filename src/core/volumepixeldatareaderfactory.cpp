#include "volumepixeldatareaderfactory.h"

#include "computezspacingpostprocessor.h"
#include "dicomtagreader.h"
#include "pixelspacingamenderpostprocessor.h"
#include "coresettings.h"
#include "image.h"
#include "logging.h"
#include "patient.h"
#include "volume.h"
#include "volumepixeldatareadervtk.h"
#include "volumepixeldatareadervtkdcmtk.h"
#include "volumepixeldatareadervtkgdcm.h"

#include <QList>

namespace dview {

namespace {


bool hasJPEG2000TransferSyntax(const Volume *volume)
{
    const QString JPEG2000LosslessOnlyTransferSyntax = "1.2.840.10008.1.2.4.90";
    const QString JPEG2000TransferSyntax = "1.2.840.10008.1.2.4.91";

    foreach (Image *image, volume->getImages())
    {
        if (image->getTransferSyntaxUID() == JPEG2000LosslessOnlyTransferSyntax || image->getTransferSyntaxUID() == JPEG2000TransferSyntax)
        {
            return true;
        }
    }

    return false;
}



bool hasSegmentedPalette(const Volume *volume)
{
    
    if (volume->getImage(0)->getPhotometricInterpretation() == PhotometricInterpretation::Palette_Color)
    {
        DICOMTagReader tagReader(volume->getImage(0)->getPath());
        return tagReader.tagExists(DICOMSegmentedRedPaletteColorLookupTableData);
    }
    else
    {
        return false;
    }
}

}

void VolumePixelDataReaderFactory::setVolume(Volume *volume)
{
    m_chosenReaderType = getSuitableReader(volume);
}

VolumePixelDataReader* VolumePixelDataReaderFactory::getReader() const
{
    VolumePixelDataReader *reader = 0;

    switch (m_chosenReaderType)
    {
        case VTKDCMTKPixelDataReader:
            reader = new VolumePixelDataReaderVTKDCMTK();
            DEBUG_LOG("Volume pixel data will be read using VTK-DCMTK");
            break;

        case VTKGDCMPixelDataReader:
            reader = new VolumePixelDataReaderVTKGDCM();
            DEBUG_LOG("Volume pixel data will be read using VTK-GDCM");
            break;

        case VTKPixelDataReader:
            reader = new VolumePixelDataReaderVtk();
            DEBUG_LOG("Volume pixel data will be read using VTK");
            break;
    }

    return reader;
}

QQueue< QSharedPointer<Postprocessor> > VolumePixelDataReaderFactory::getPostprocessors() const
{
    QQueue< QSharedPointer<Postprocessor> > postprocessors;

    switch (m_chosenReaderType)
    {
        case VTKDCMTKPixelDataReader:
        case VTKGDCMPixelDataReader:
            postprocessors.enqueue(QSharedPointer<Postprocessor>(new ComputeZSpacingPostprocessor()));
            postprocessors.enqueue(QSharedPointer<Postprocessor>(new PixelSpacingAmenderPostProcessor()));
            break;

        default:
            break;
    }

    return postprocessors;
}

VolumePixelDataReaderFactory::PixelDataReaderType VolumePixelDataReaderFactory::getSuitableReader(Volume *volume) const
{
    QScopedPointer<SettingsInterface> settings(this->getSettings());
    PixelDataReaderType readerType;

    
    
    if (!mustForceReaderLibraryBackdoor(volume, readerType))
    {
        
        if (volume->getPatient()->getID().startsWith("Non-DICOM"))
        {
            
            return VolumePixelDataReaderFactory::VTKPixelDataReader;
        }
        else if (hasJPEG2000TransferSyntax(volume) || hasSegmentedPalette(volume))
        {
            
            return VolumePixelDataReaderFactory::VTKGDCMPixelDataReader;
        }
        else
        {
            
            return VolumePixelDataReaderFactory::VTKDCMTKPixelDataReader;
        }
    }

    return readerType;
}

bool VolumePixelDataReaderFactory::mustForceReaderLibraryBackdoor(Volume *volume, PixelDataReaderType &forcedReaderLibrary) const
{
    Q_ASSERT(volume);

    bool forceLibrary = false;
    QScopedPointer<SettingsInterface> settings(this->getSettings());

    
    QString forceReadingWithSpecfiedLibrary = settings->getValue(CoreSettings::ForcedImageReaderLibrary).toString().trimmed();
    if (forceReadingWithSpecfiedLibrary == "vtk")
    {
        INFO_LOG("Force read everything with VTK-GDCM");
        forcedReaderLibrary = VTKGDCMPixelDataReader;
        forceLibrary = true;
    }
    else if (forceReadingWithSpecfiedLibrary == "vtkdcmtk")
    {
        INFO_LOG("Force read everything with VTK-DCMTK");
        forcedReaderLibrary = VTKDCMTKPixelDataReader;
        forceLibrary = true;
    }

    
    if (!forceLibrary)
    {
        
        QString modality = volume->getModality();

        
        QStringList forceVTKForModalities = settings->getValue(CoreSettings::ForceVTKImageReaderForSpecifiedModalities).toString().trimmed().split("\\");
        if (forceVTKForModalities.contains(modality))
        {
            INFO_LOG("Force read current volume with VTK-GDCM because its modality is " + modality);
            forcedReaderLibrary = VTKGDCMPixelDataReader;
            forceLibrary = true;
        }
    }

    return forceLibrary;
}

SettingsInterface* VolumePixelDataReaderFactory::getSettings() const
{
    return new Settings();
}

}
