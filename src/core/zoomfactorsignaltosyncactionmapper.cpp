#include "zoomfactorsignaltosyncactionmapper.h"

#include "qviewer.h"
#include "zoomfactorsyncaction.h"

namespace dview {

ZoomFactorSignalToSyncActionMapper::ZoomFactorSignalToSyncActionMapper(QObject *parent)
 : SignalToSyncActionMapper(parent)
{
}

ZoomFactorSignalToSyncActionMapper::~ZoomFactorSignalToSyncActionMapper()
{
}

void ZoomFactorSignalToSyncActionMapper::mapProperty()
{
    if (m_viewer)
    {
        mapToSyncAction(m_viewer->getCurrentZoomFactor()  / m_viewer->getRenderWindowSize().height(), QPoint(m_viewer->width() / 2, m_viewer->height() / 2));
    }
}

void ZoomFactorSignalToSyncActionMapper::mapSignal()
{
    if (m_viewer)
    {
        connect(m_viewer, &QViewer::zoomChanged, this, &ZoomFactorSignalToSyncActionMapper::mapToSyncAction);
    }
}

void ZoomFactorSignalToSyncActionMapper::unmapSignal()
{
    if (m_viewer)
    {
        disconnect(m_viewer, &QViewer::zoomChanged, this, &ZoomFactorSignalToSyncActionMapper::mapToSyncAction);
    }
}

void ZoomFactorSignalToSyncActionMapper::mapToSyncAction(double factor, QPoint zoomCenter)
{
    if (!m_mappedSyncAction)
    {
        m_mappedSyncAction = new ZoomFactorSyncAction();
    }
    static_cast<ZoomFactorSyncAction*>(m_mappedSyncAction)->setZoomFactor(factor);
    static_cast<ZoomFactorSyncAction*>(m_mappedSyncAction)->setZoomCenter(zoomCenter);
    
    emit actionMapped(m_mappedSyncAction);
}

} 
