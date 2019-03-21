#include "voilutpresetstool.h"
#include "q2dviewer.h"
#include "logging.h"
#include "voilutpresetstooldata.h"


#include <vtkCommand.h>
#include <vtkRenderWindowInteractor.h>

namespace dview {

VoiLutPresetsTool::VoiLutPresetsTool(QViewer *viewer, QObject *parent)
 : Tool(viewer, parent), m_myToolData(0), m_defaultPresetsIndex(0)
{
    m_toolName = "VoiLutPresetsTool";

    setToolData(m_viewer->getVoiLutData());
    m_characterIndexMap.insert('1', 0);
    m_characterIndexMap.insert('2', 1);
    m_characterIndexMap.insert('3', 2);
    m_characterIndexMap.insert('4', 3);
    m_characterIndexMap.insert('5', 4);
    m_characterIndexMap.insert('6', 5);
    m_characterIndexMap.insert('7', 6);
    m_characterIndexMap.insert('8', 7);
    m_characterIndexMap.insert('9', 8);
    m_characterIndexMap.insert('0', 9);
    
    

    
    m_characterIndexMap.insert(33, 10);
    
    m_characterIndexMap.insert(34, 11);
    
    m_characterIndexMap.insert(-73, 12);
    
    m_characterIndexMap.insert(36, 13);
    
    m_characterIndexMap.insert(37, 14);
    
    m_characterIndexMap.insert(38, 15);
    
    m_characterIndexMap.insert(47, 16);
    
    m_characterIndexMap.insert(40, 17);
    
    m_characterIndexMap.insert(41, 18);
    
    m_characterIndexMap.insert(61, 19);

    
    connect(viewer, SIGNAL(volumeChanged(Volume*)), SLOT(updateVoiLutData()));
}

VoiLutPresetsTool::~VoiLutPresetsTool()
{
}

void VoiLutPresetsTool::handleEvent(unsigned long eventID)
{
    switch (eventID)
    {
        case vtkCommand::KeyPressEvent:
            
            
            if (!m_viewer->getInteractor()->GetControlKey() && !m_viewer->getInteractor()->GetAltKey())
            {
                applyPreset(m_viewer->getInteractor()->GetKeyCode());
            }
            break;

        default:
            break;
    }
}

void VoiLutPresetsTool::applyPreset(char key)
{
    if (m_standardPresets.isEmpty())
    {
        return;
    }

    QString preset;

    if (!m_characterIndexMap.contains(key))
    {
        
        if (key == -70)
        {
            if (!m_defaultPresets.isEmpty())
            {
                if (m_defaultPresets.contains(m_myToolData->getCurrentPresetName()))
                {
                    m_defaultPresetsIndex = (m_defaultPresets.indexOf(m_myToolData->getCurrentPresetName()) + 1) % m_defaultPresets.count();
                }
                else
                {
                    m_defaultPresetsIndex = 0;
                }

                preset = m_defaultPresets.at(m_defaultPresetsIndex);

                DEBUG_LOG(QString("default Preset index: %1").arg(m_defaultPresetsIndex));
            }
        }
    }
    else
    {
        int presetIndex = m_characterIndexMap.value(key);
        if (presetIndex < m_standardPresets.count())
        {
            preset = m_standardPresets.at(presetIndex);
            m_defaultPresetsIndex = 0;
        }
    }

    m_myToolData->selectPreset(preset);
}

void VoiLutPresetsTool::updateVoiLutData()
{
    m_defaultPresetsIndex = 0;
    if (!m_myToolData)
    {
        DEBUG_LOG("No tenim tooldata de window level!");
    }
    else
    {
        m_defaultPresets.clear();
        m_defaultPresets = m_myToolData->getDescriptionsFromGroup(VoiLutPresetsToolData::FileDefined) +
                           m_myToolData->getDescriptionsFromGroup(VoiLutPresetsToolData::AutomaticPreset);
    }
}

void VoiLutPresetsTool::setToolData(ToolData *toolData)
{
    m_toolData = toolData;
    m_myToolData = qobject_cast<VoiLutPresetsToolData*>(toolData);
    if (!m_myToolData)
    {
        DEBUG_LOG("El tooldata proporcionat no és un WindwoLevelPresetsToolData que és l'esperat");
    }
    else
    {
        m_standardPresets.clear();
        m_standardPresets = m_myToolData->getDescriptionsFromGroup(VoiLutPresetsToolData::StandardPresets);

        m_defaultPresets.clear();
        m_defaultPresets = m_myToolData->getDescriptionsFromGroup(VoiLutPresetsToolData::FileDefined) +
                           m_myToolData->getDescriptionsFromGroup(VoiLutPresetsToolData::AutomaticPreset);
    }
}

}
