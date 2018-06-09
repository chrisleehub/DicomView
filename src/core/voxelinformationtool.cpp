#include "voxelinformationtool.h"
#include "q2dviewer.h"
#include "volume.h"
#include "drawertext.h"
#include "drawer.h"
#include "voxel.h"
#include "logging.h"
#include "standarduptakevaluemeasurehandler.h"
#include "sliceorientedvolumepixeldata.h"

#include <vtkCommand.h>

namespace dview {

VoxelInformationTool::VoxelInformationTool(QViewer *viewer, QObject *parent)
 : Tool(viewer, parent), m_caption(0)
{
    m_toolName = "VoxelInformationTool";

    m_2DViewer = Q2DViewer::castFromQViewer(viewer);
    createCaption();
    connect(m_2DViewer, SIGNAL(sliceChanged(int)), SLOT(updateCaption()));
    connect(m_2DViewer, SIGNAL(phaseChanged(int)), SLOT(updateCaption()));
    connect(m_2DViewer, SIGNAL(cameraChanged()), SLOT(updateCaption()));
    connect(m_2DViewer, SIGNAL(viewChanged(int)), SLOT(updateCaption()));
}

VoxelInformationTool::~VoxelInformationTool()
{
    if (m_caption)
    {
        
        m_caption->decreaseReferenceCount();
        delete m_caption;
    }
}

void VoxelInformationTool::handleEvent(unsigned long eventID)
{
    switch (eventID)
    {
        case vtkCommand::MouseMoveEvent:
            updateCaption();
            break;

        case vtkCommand::EnterEvent:
            break;

        case vtkCommand::LeaveEvent:
            m_caption->visibilityOff();
            m_caption->update();
            m_2DViewer->restoreRenderingQuality();
            m_2DViewer->render();
            break;

        default:
            break;
    }
}

void VoxelInformationTool::createCaption()
{
    if (!m_caption)
    {
        m_caption = new DrawerText;
        
        m_caption->increaseReferenceCount();
        
        m_caption->visibilityOff();
        m_2DViewer->getDrawer()->draw(m_caption);
    }
}

void VoxelInformationTool::updateCaption()
{
    
    if (!m_caption || !m_2DViewer->underMouse())
    {
        return;
    }

    
    QStringList inputsCaptions;
    for (int i = 0; i < m_2DViewer->getNumberOfInputs(); ++i)
    {
        double xyz[3];
        if (m_2DViewer->getCurrentCursorImageCoordinateOnInput(xyz, i))
        {
            QString caption = computeVoxelValueOnInput(xyz, i);

            if (m_2DViewer->getNumberOfInputs() > 1)
            {
                caption += " (" + m_2DViewer->getInput(i)->getModality() + ")";
            }

            inputsCaptions << caption;
        }
    }

    
    if (!inputsCaptions.isEmpty())
    {
        double attachmentPoint[3];
        QString horizontalJustification, verticalJustification;
        computeCaptionAttachmentPointAndTextAlignment(attachmentPoint, horizontalJustification, verticalJustification);

        
        m_caption->visibilityOn();
        m_caption->setAttachmentPoint(attachmentPoint);
        m_caption->setHorizontalJustification(horizontalJustification);
        m_caption->setVerticalJustification(verticalJustification);
        m_caption->setText(inputsCaptions.join("\n"));
        m_caption->update();
    }
    else
    {
        m_caption->visibilityOff();
        m_caption->update();
    }
    m_2DViewer->render();
}

QString VoxelInformationTool::computeVoxelValueOnInput(double worldCoordinate[3], int i)
{
    SliceOrientedVolumePixelData pixelData = m_2DViewer->getCurrentPixelDataFromInput(i);
    Voxel voxel = pixelData.getVoxelValue(worldCoordinate);
    
    if (voxel.getNumberOfComponents() == 1 && m_2DViewer->getInput(i)->getModality() == "PT")
    {
        Image *petImage = m_2DViewer->getCurrentDisplayedImageOnInput(i);
        if (!petImage)
        {
            petImage = m_2DViewer->getInput(i)->getImage(0);
        }

        StandardUptakeValueMeasureHandler suvHandler;
        suvHandler.setImage(petImage);
        if (suvHandler.canComputePreferredFormula())
        {
            double value = suvHandler.computePreferredFormula(voxel.getComponent(0));
            return QString::number(value, 'f', 2) + " " + suvHandler.getComputedFormulaUnits() + " " + tr("SUV (%1)").arg(suvHandler.getComputedFormulaLabel());
        }
    }

    return voxel.getAsQString() + " " + m_2DViewer->getInput(i)->getPixelUnits();
}

void VoxelInformationTool::computeCaptionAttachmentPointAndTextAlignment(double attachmentPoint[3], QString &horizontalJustification,
                                                                         QString &verticalJustification)
{
    
    horizontalJustification = "Right";
    verticalJustification = "Top";
    
    int marginPixels = 50;
    
    QSize viewportSize = m_2DViewer->getRenderWindowSize();
    QPoint cursorPosition = m_2DViewer->getEventPosition();

    
    QPoint adjustedCursorPosition = cursorPosition;

    bool insideMargins = true;
    
    if (cursorPosition.y() > viewportSize.height() - marginPixels)
    {
        adjustedCursorPosition.setY(viewportSize.height() - marginPixels);
        verticalJustification = "Bottom";
        insideMargins = false;
    }

    
    if (cursorPosition.y() < marginPixels)
    {
        adjustedCursorPosition.setY(marginPixels);
        verticalJustification = "Top";
        insideMargins = false;
    }

    
    if (cursorPosition.x() > viewportSize.width() - marginPixels)
    {
        adjustedCursorPosition.setX(viewportSize.width() - marginPixels);
        horizontalJustification = "Right";
        insideMargins = false;
    }

    
    if (cursorPosition.x() < marginPixels)
    {
        adjustedCursorPosition.setX(marginPixels);
        horizontalJustification = "Left";
        insideMargins = false;
    }

    if (insideMargins)
    {
        adjustedCursorPosition.rx() -= 5;
        adjustedCursorPosition.ry() += 5;
    }

    
    m_2DViewer->computeDisplayToWorld(adjustedCursorPosition.x(), adjustedCursorPosition.y(), 0.0, attachmentPoint);
}

}
