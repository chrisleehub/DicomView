#include "measurementtool.h"

#include "q2dviewer.h"
#include "volume.h"
#include "measurementmanager.h"
#include "measurecomputer.h"

namespace dview {

MeasurementTool::MeasurementTool(QViewer *viewer, QObject *parent)
 : Tool(viewer, parent)
{
    m_2DViewer = Q2DViewer::castFromQViewer(viewer);
}

MeasurementTool::~MeasurementTool()
{
}

QString MeasurementTool::getMeasurementString()
{
    MeasureComputer *measureComputer = getMeasureComputer();
    QString measurementString = MeasurementManager::getMeasurementForDisplay(measureComputer, getImageForMeasurement(), m_2DViewer->getMainInput()->getSpacing(),
        MeasurementManager::getConfiguredDisplayVerbosity());
    delete measureComputer;

    return measurementString;
}

double MeasurementTool::getMeasurement() const
{
    QScopedPointer<MeasureComputer> measureComputer(getMeasureComputer());
    return measureComputer->computeMeasure(getImageForMeasurement(), m_2DViewer->getMainInput()->getSpacing());
}

MeasurementManager::MeasurementUnitsType MeasurementTool::getMeasurementUnits() const
{
    return MeasurementManager::getMeasurementUnits(getImageForMeasurement());
}

Image* MeasurementTool::getImageForMeasurement() const
{
    if (!m_2DViewer)
    {
        return 0;
    }
    
    Image *image = m_2DViewer->getCurrentDisplayedImage();
    if (!image)
    {
        
        
        image = m_2DViewer->getMainInput()->getImage(0);
    }

    return image;
}

} 
