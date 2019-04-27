#include "voiluthelper.h"

#include "volume.h"
#include "volumehelper.h"
#include "voilutpresetstooldata.h"
#include "image.h"
#include "logging.h"

namespace dview {

const double VoiLutHelper::DefaultPETWindowWidthThreshold = 0.5;

VoiLutHelper::VoiLutHelper()
{
}

void VoiLutHelper::initializeVoiLutData(VoiLutPresetsToolData *voiLutData, Volume *volume)
{
    if (!volume)
    {
        return;
    }

    voiLutData->removePresetsFromGroup(VoiLutPresetsToolData::FileDefined);
    voiLutData->removePresetsFromGroup(VoiLutPresetsToolData::AutomaticPreset);

    
    
    
    int index = volume->getNumberOfSlicesPerPhase() / 2;

    int voiLutCount = 0;
    Image *image = volume->getImage(index);
    if (image)
    {
        voiLutCount = image->getNumberOfVoiLuts();
    }
    else
    {
        DEBUG_LOG(QString("Índex [%1] fora de rang. No s'ha pogut obtenir la imatge indicada del volum actual.").arg(index));
    }

    if (voiLutCount > 0)
    {
        for (int i = 0; i < voiLutCount; i++)
        {
            VoiLut voiLut = getDefaultVoiLutForPresentation(image, i);
            voiLutData->addPreset(voiLut, VoiLutPresetsToolData::FileDefined);
        }
    }

    
    WindowLevel automaticWindowLevel = getCurrentAutomaticWindowLevel(volume);
    voiLutData->addPreset(automaticWindowLevel, VoiLutPresetsToolData::AutomaticPreset);

    selectDefaultPreset(voiLutData, volume);
}

VoiLut VoiLutHelper::getDefaultVoiLutForPresentation(Image *image, int index)
{
    if (!image)
    {
        return VoiLut();
    }

    VoiLut voiLut = image->getVoiLut(index);
    if (voiLut.isLut() || voiLut.getWindowLevel().isValid())
    {
        if (voiLut.getExplanation().isEmpty())
        {
            voiLut.setExplanation(getDefaultVoiLutDescription(index));
        }
    }

    return voiLut;
}

void VoiLutHelper::selectDefaultPreset(VoiLutPresetsToolData *voiLutData, Volume *volume)
{
    if (!voiLutData)
    {
        return;
    }

    QList<VoiLut> filePresets = voiLutData->getPresetsFromGroup(VoiLutPresetsToolData::FileDefined);

    
    if (!filePresets.isEmpty() && !VolumeHelper::isPrimaryPET(volume))
    {
        voiLutData->setCurrentPreset(filePresets.first());
    }
    else
    {
        QList<VoiLut> automaticPresets = voiLutData->getPresetsFromGroup(VoiLutPresetsToolData::AutomaticPreset);
        voiLutData->setCurrentPreset(automaticPresets.first());
    }
}

QString VoiLutHelper::getDefaultVoiLutDescription(int index)
{
    return QObject::tr("Default %1").arg(index);
}

WindowLevel VoiLutHelper::getCurrentAutomaticWindowLevel(Volume *volume)
{
    WindowLevel automaticWindowLevel;
    automaticWindowLevel.setName(QObject::tr("Auto"));

    if (volume)
    {
        double range[2];
        volume->getScalarRange(range);
        
        double windowWidth = range[1] - range[0];
        if (VolumeHelper::isPrimaryPET(volume) || VolumeHelper::isPrimaryNM(volume))
        {
            windowWidth *= DefaultPETWindowWidthThreshold;
        }

        double windowCenter = range[0] + (windowWidth * 0.5);

        automaticWindowLevel.setWidth(windowWidth);
        automaticWindowLevel.setCenter(windowCenter);
    }
    else
    {
        DEBUG_LOG("No input to compute automatic ww/wl. Undefined values.");
    }

    return automaticWindowLevel;
}

} 
