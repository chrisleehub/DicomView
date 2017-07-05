#include "voilutsignaltosyncactionmapper.h"

#include "q2dviewer.h"
#include "voilutpresetstooldata.h"
#include "voilutsyncaction.h"

namespace dview {

VoiLutSignalToSyncActionMapper::VoiLutSignalToSyncActionMapper(QObject *parent)
 : SignalToSyncActionMapper(parent)
{
}

VoiLutSignalToSyncActionMapper::~VoiLutSignalToSyncActionMapper()
{
}

void VoiLutSignalToSyncActionMapper::mapProperty()
{
    Q2DViewer *viewer2D = Q2DViewer::castFromQViewer(m_viewer);
    if (viewer2D)
    {
        for (int i = 0; i < viewer2D->getNumberOfInputs(); i++)
        {
            mapToSyncAction(viewer2D->getInput(i), viewer2D->getVoiLutDataForVolume(i)->getCurrentPreset());
        }
    }
}

void VoiLutSignalToSyncActionMapper::mapSignal()
{
    Q2DViewer *viewer2D = Q2DViewer::castFromQViewer(m_viewer);
    if (viewer2D)
    {
        for (int i = 0; i < viewer2D->getNumberOfInputs(); i++)
        {
            Volume *volume = viewer2D->getInput(i);
            connections.append(connect(viewer2D->getVoiLutDataForVolume(i), &VoiLutPresetsToolData::currentPresetChanged, [=](const VoiLut &voiLut) {
                mapToSyncAction(volume, voiLut);
            }));
            connections.append(connect(viewer2D->getVoiLutDataForVolume(i), &VoiLutPresetsToolData::presetSelected, [=](const VoiLut &voiLut) {
                mapToSyncAction(volume, voiLut);
            }));
        }
    }
}

void VoiLutSignalToSyncActionMapper::unmapSignal()
{
    Q2DViewer *viewer2D = Q2DViewer::castFromQViewer(m_viewer);
    if (viewer2D)
    {
        while (!connections.isEmpty())
        {
            disconnect(connections.takeLast());
        }
    }
}

void VoiLutSignalToSyncActionMapper::mapToSyncAction(Volume *volume, const VoiLut &voiLut)
{
    if (!m_mappedSyncAction)
    {
        m_mappedSyncAction = new VoiLutSyncAction();
    }
    static_cast<VoiLutSyncAction*>(m_mappedSyncAction)->setVolume(volume);
    static_cast<VoiLutSyncAction*>(m_mappedSyncAction)->setVoiLut(voiLut);
    
    emit actionMapped(m_mappedSyncAction);
}

} 
