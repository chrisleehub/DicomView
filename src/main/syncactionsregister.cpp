#include "syncactionsregister.h"

#include "signaltosyncactionmapperfactoryregister.h"



#include "voilutsignaltosyncactionmapper.h"
#include "zoomfactorsignaltosyncactionmapper.h"
#include "pansignaltosyncactionmapper.h"
#include "imageorientationsignaltosyncactionmapper.h"
#include "phasesignaltosyncactionmapper.h"
#include "thickslabsignaltosyncactionmapper.h"


#include "voilutsyncaction.h"
#include "zoomfactorsyncaction.h"
#include "pansyncaction.h"
#include "imageorientationsyncaction.h"
#include "phasesyncaction.h"
#include "thickslabsyncaction.h"

namespace dview {

void SyncActionsRegister::registerSyncActions()
{
    
    static SignalToSyncActionMapperFactoryRegister<VoiLutSignalToSyncActionMapper> registerVoiLutSignalToSyncActionMapper(VoiLutSyncAction().getMetaData());
    static SignalToSyncActionMapperFactoryRegister<ZoomFactorSignalToSyncActionMapper> registerZoomFactorSignalToSyncActionMapper(ZoomFactorSyncAction().getMetaData());
    static SignalToSyncActionMapperFactoryRegister<PanSignalToSyncActionMapper> registerPanSignalToSyncActionMapper(PanSyncAction().getMetaData());
    static SignalToSyncActionMapperFactoryRegister<ImageOrientationSignalToSyncActionMapper> registerImageOrientationSignalToSyncActionMapper(ImageOrientationSyncAction().getMetaData());
    static SignalToSyncActionMapperFactoryRegister<PhaseSignalToSyncActionMapper> registerPhaseSignalToSyncActionMapper(PhaseSyncAction().getMetaData());
    static SignalToSyncActionMapperFactoryRegister<ThickSlabSignalToSyncActionMapper> registerThickSlabSignalToSyncActionMapper(ThickSlabSyncAction().getMetaData());
}

}
