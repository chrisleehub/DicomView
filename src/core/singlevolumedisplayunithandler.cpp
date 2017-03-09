#include "singlevolumedisplayunithandler.h"

#include "volumedisplayunit.h"

#include <vtkImageStack.h>

namespace dview {

SingleVolumeDisplayUnitHandler::SingleVolumeDisplayUnitHandler(QObject *parent)
 : GenericVolumeDisplayUnitHandler(parent)
{
}

SingleVolumeDisplayUnitHandler::~SingleVolumeDisplayUnitHandler()
{
}

int SingleVolumeDisplayUnitHandler::getMaximumNumberOfInputs() const
{
    return 1;
}

} 
