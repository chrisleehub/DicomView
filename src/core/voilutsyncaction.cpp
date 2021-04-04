#include "voilutsyncaction.h"

#include "anyinputsynccriterion.h"
#include "q2dviewer.h"
#include "voilutpresetstooldata.h"

namespace dview {

VoiLutSyncAction::VoiLutSyncAction()
 : SyncAction()
{
}

VoiLutSyncAction::~VoiLutSyncAction()
{
}

void VoiLutSyncAction::setVoiLut(const VoiLut &voiLut)
{
    m_voiLut = voiLut;
}

void VoiLutSyncAction::setVolume(Volume *volume)
{
    m_volume = volume;
}

void VoiLutSyncAction::run(QViewer *viewer)
{
    Q2DViewer *viewer2D = Q2DViewer::castFromQViewer(viewer);

    if (viewer2D)
    {
        if (viewer2D->containsVolume(m_volume))
        {
            int index = viewer2D->indexOfVolume(m_volume);
            VoiLutPresetsToolData *currentVoiLutPresetsToolData = viewer2D->getVoiLutDataForVolume(index);

            
            if (currentVoiLutPresetsToolData->containsPreset(m_voiLut.getExplanation()) &&
                    currentVoiLutPresetsToolData->getGroup(m_voiLut.getExplanation()) != VoiLutPresetsToolData::CustomPreset)
            {
                VoiLut voiLut = currentVoiLutPresetsToolData->getFromDescription(m_voiLut.getExplanation());
                viewer2D->setVoiLutInVolume(index, voiLut);
            }
            else
            {
                viewer2D->setVoiLutInVolume(index, m_voiLut);
            }
        }
    }
    else
    {
        if (viewer->getMainInput() == m_volume)
        {
            viewer->getVoiLutData()->setCurrentPreset(m_voiLut);
        }
    }
}

void VoiLutSyncAction::setupMetaData()
{
    
    m_metaData = SyncActionMetaData("VoiLutSyncAction", QObject::tr("VOI LUT"), "windowLevel");
}

void VoiLutSyncAction::setupDefaultSyncCriteria()
{
    m_defaultSyncCriteria << new AnyInputSyncCriterion();
}

} 
