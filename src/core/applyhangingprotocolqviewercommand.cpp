// note: reviewed
﻿#include "applyhangingprotocolqviewercommand.h"

#include "q2dviewerwidget.h"
#include "hangingprotocoldisplayset.h"
#include "hangingprotocolimageset.h"
#include "voilutpresetstooldata.h"
#include "q2dviewer.h"
#include "logging.h"

namespace dview {

ApplyHangingProtocolQViewerCommand::ApplyHangingProtocolQViewerCommand(Q2DViewerWidget *viewer, HangingProtocolDisplaySet *displaySet, QObject *parent)
 : QViewerCommand(parent)
{
    m_viewerWidget = viewer;
    m_displaySet = displaySet;
}

void ApplyHangingProtocolQViewerCommand::execute()
{
    
    
    m_viewerWidget->enableSynchronization(false);

    this->applyDisplayTransformations(m_viewerWidget->getViewer(), m_displaySet);

    if (!m_displaySet->getToolActivation().isEmpty())
    {
        
        if (m_displaySet->getToolActivation() == "synchronization")
        {
            
            m_viewerWidget->enableSynchronization(true);
        }
    }
}

void ApplyHangingProtocolQViewerCommand::applyDisplayTransformations(Q2DViewer *viewer, HangingProtocolDisplaySet *displaySet)
{
    viewer->enableRendering(false);

    QString reconstruction = displaySet->getReconstruction();
    if (!reconstruction.isEmpty())
    {
        if (reconstruction == "SAGITAL")
        {
            viewer->resetViewToSagital();
        }
        else if (reconstruction == "CORONAL")
        {
            viewer->resetViewToCoronal();
        }
        else if (reconstruction == "AXIAL")
        {
            viewer->resetViewToAxial();
        }
        else
        {
            DEBUG_LOG("Field reconstruction in XML hanging protocol has an error");
        }
    }

    int phase = displaySet->getPhase();
    if (phase > -1)
    {
        viewer->setPhase(phase);
    }

    
    
    if (displaySet->getSliceModifiedForVolumes() != -1 && reconstruction.isEmpty())
    {
        viewer->setSlice(displaySet->getSliceModifiedForVolumes());
    }
    else if (displaySet->getSlice() != -1)
    {
        viewer->setSlice(displaySet->getSlice());
    }

    
    viewer->setImageOrientation(displaySet->getPatientOrientation());
    QString alignment = displaySet->getAlignment();
    if (!alignment.isEmpty())
    {
        if (alignment == "right")
        {
            viewer->alignRight();
        }
        else if (alignment == "left")
        {
            viewer->alignLeft();
        }
    }
    else
    {
        viewer->setAlignPosition(Q2DViewer::AlignCenter);
    }

    if (displaySet->getWindowCenter() != -1 && displaySet->getWindowWidth() != -1)
    {
        viewer->getVoiLutData()->setCustomVoiLut(WindowLevel(displaySet->getWindowWidth(), displaySet->getWindowCenter()));
    }

    viewer->enableRendering(true);
    viewer->render();
}

} 
