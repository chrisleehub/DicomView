#include "pairedvolumedisplayunithandler.h"

namespace dview {

PairedVolumeDisplayUnitHandler::PairedVolumeDisplayUnitHandler(QObject *parent)
 : GenericVolumeDisplayUnitHandler(parent)
{
}

PairedVolumeDisplayUnitHandler::~PairedVolumeDisplayUnitHandler()
{
}

int PairedVolumeDisplayUnitHandler::getMaximumNumberOfInputs() const
{
    return 2;
}

} 
