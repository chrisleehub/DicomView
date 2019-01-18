#include "nmvolumedisplayunithandler.h"

#include "defaulttransferfunctionselector.h"
#include "transferfunctionmodel.h"
#include "transferfunctionmodelfiller.h"
#include "volumedisplayunit.h"

namespace dview {

NMVolumeDisplayUnitHandler::NMVolumeDisplayUnitHandler(QObject *parent)
    : SingleVolumeDisplayUnitHandler(parent)
{
}

NMVolumeDisplayUnitHandler::~NMVolumeDisplayUnitHandler()
{
}

void NMVolumeDisplayUnitHandler::setupDefaultTransferFunctions()
{
    int index = DefaultTransferFunctionSelector().getDefaultTransferFunctionForNM(m_transferFunctionModel);

    if (index >= 0)
    {
        this->getMainVolumeDisplayUnit()->setTransferFunction(m_transferFunctionModel->getTransferFunction(index));
    }
}

} 
