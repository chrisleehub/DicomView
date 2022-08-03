#include "nmctvolumedisplayunithandler.h"

#include "transferfunctionmodel.h"
#include "transferfunctionmodelfiller.h"
#include "volume.h"
#include "image.h"
#include "series.h"
#include "volumedisplayunit.h"
#include "imagepipeline.h"
#include "defaulttransferfunctionselector.h"


namespace dview {

NMCTVolumeDisplayUnitHandler::NMCTVolumeDisplayUnitHandler(QObject *parent)
    : PairedVolumeDisplayUnitHandler(parent)
{
}

NMCTVolumeDisplayUnitHandler::~NMCTVolumeDisplayUnitHandler()
{
}

void NMCTVolumeDisplayUnitHandler::setupDefaultTransferFunctions()
{
    VolumeDisplayUnit *nmUnit = getNMDisplayUnit();

    if (nmUnit)
    {
        int index = DefaultTransferFunctionSelector().getDefaultTransferFunctionForNMCT(m_transferFunctionModel);

        if (index >= 0)
        {
            nmUnit->setTransferFunction(m_transferFunctionModel->getTransferFunction(index));
        }
    }
}

void NMCTVolumeDisplayUnitHandler::updateMainDisplayUnitIndex()
{
    if (getNumberOfInputs() == 2)
    {
        if (m_displayUnits.at(1)->getVolume()->getModality() == "CT")
        {
            m_displayUnits.move(0, 1);
        }
    }
}

VolumeDisplayUnit* NMCTVolumeDisplayUnitHandler::getNMDisplayUnit() const
{
    VolumeDisplayUnit *nmUnit = 0;

    foreach (VolumeDisplayUnit *unit, m_displayUnits)
    {
        if (unit->getVolume()->getModality() == "NM")
        {
            nmUnit = unit;
            break;
        }
    }

    return nmUnit;
}

} 
