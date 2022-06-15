#include "volumereaderjobfactory.h"

#include <ThreadWeaver/ThreadWeaver>
#include <ThreadWeaver/DebuggingAids>
#include <ThreadWeaver/Queue>

#include "volumereaderjob.h"
#include "volume.h"
#include "logging.h"
#include "coresettings.h"
#include "volumerepository.h"
#include "image.h"
#include "series.h"

#include <QApplication>
#include <QMutex>

namespace dview {

VolumeReaderJobFactory::VolumeReaderJobFactory(QObject *parent)
 : QObject(parent)
{
}

VolumeReaderJobFactory::~VolumeReaderJobFactory()
{
    m_volumesLoading.clear();
    m_volumeRequesters.clear();

    this->getWeaverInstance()->dequeue();
    this->getWeaverInstance()->requestAbort();
    this->getWeaverInstance()->shutDown();

    
    
    
    QApplication::processEvents();

    DEBUG_LOG("VolumeReaderJobFactory is closed");
}

void VolumeReaderJobFactory::read(void *requester, Volume *volume)
{
    int id = volume->getIdentifier().getValue();
    DEBUG_LOG(QString("Begin reading volume: %1").arg(id));

    if (this->isVolumeLoading(volume))
    {
        
        
        
        DEBUG_LOG(QString("Volume already loading: %1").arg(id));
        m_volumeRequesters.insert(id, requester);
    }
    else
    {
        VolumeReaderJob *volumeReaderJob = new VolumeReaderJob(volume);
        QSharedPointer<VolumeReaderJob> jobPointer(volumeReaderJob);
        assignResourceRestrictionPolicy(volumeReaderJob);

        connect(volumeReaderJob, &VolumeReaderJob::progress, this, &VolumeReaderJobFactory::onJobProgress);
        connect(volumeReaderJob, &VolumeReaderJob::done, this, &VolumeReaderJobFactory::onJobDone);
        

        m_volumesLoading.insert(id, jobPointer);
        m_volumeRequesters.insert(id, requester);

        ThreadWeaver::Queue *queue = this->getWeaverInstance();
        queue->enqueue(jobPointer);
    }
}

void VolumeReaderJobFactory::cancelRead(void *requester, Volume *volume)
{
    int id = volume->getIdentifier().getValue();
    DEBUG_LOG(QString("A requester is not interested anymore in reading volume: %1").arg(id));

    if (!this->isVolumeLoading(volume))
    {
        DEBUG_LOG(QString("The volume %1 is not loading. Maybe it has already finished or the caller is trolling me").arg(id));
        return;
    }

    m_volumeRequesters.remove(id, requester);

    if (!m_volumeRequesters.contains(id))
    {
        DEBUG_LOG(QString("No requesters left for volume %1").arg(id));
        
        
        
    }
}

void VolumeReaderJobFactory::assignResourceRestrictionPolicy(VolumeReaderJob *volumeReaderJob)
{
    Settings settings;
    int maximumNumberOfVolumesLoadingConcurrently = settings.getValue(CoreSettings::MaximumNumberOfVolumesLoadingConcurrently).toInt();

    if (maximumNumberOfVolumesLoadingConcurrently <= 0)
    {
        WARN_LOG(QString("Invalid value in \"%1\" setting: %2. Resetting it to default.").arg(CoreSettings::MaximumNumberOfVolumesLoadingConcurrently)
                                                                                         .arg(maximumNumberOfVolumesLoadingConcurrently));
        settings.remove(CoreSettings::MaximumNumberOfVolumesLoadingConcurrently);
        maximumNumberOfVolumesLoadingConcurrently = settings.getValue(CoreSettings::MaximumNumberOfVolumesLoadingConcurrently).toInt();
        DEBUG_LOG(QString("Default maximumNumberOfVolumesLoadingConcurrently: %1").arg(maximumNumberOfVolumesLoadingConcurrently));
    }

    m_resourceRestrictionPolicy.setCap(maximumNumberOfVolumesLoadingConcurrently);
    
    QMutexLocker locker(volumeReaderJob->mutex());
    volumeReaderJob->assignQueuePolicy(&m_resourceRestrictionPolicy);
    INFO_LOG(QString("Limitem a %1 la quantitat de volums carregant-se simultàniament.").arg(m_resourceRestrictionPolicy.cap()));
}

void VolumeReaderJobFactory::onJobProgress(ThreadWeaver::JobPointer job, int progress)
{
    VolumeReaderJob *volumeReaderJob = static_cast<VolumeReaderJob*>(job.get());
    int id = volumeReaderJob->getVolumeIdentifier().getValue();

    foreach (void *requester, m_volumeRequesters.values(id))
    {
        emit volumeReadingProgress(requester, volumeReaderJob->getVolume(), progress);
    }
}

void VolumeReaderJobFactory::onJobDone(ThreadWeaver::JobPointer job)
{
    VolumeReaderJob *volumeReaderJob = static_cast<VolumeReaderJob*>(job.get());
    int id = volumeReaderJob->getVolumeIdentifier().getValue();
    m_volumesLoading.remove(id);

    foreach (void *requester, m_volumeRequesters.values(id))
    {
        emit volumeReadingFinished(requester, volumeReaderJob);
    }

    m_volumeRequesters.remove(id);  
}

bool VolumeReaderJobFactory::isVolumeLoading(Volume *volume) const
{
    if (!volume)
    {
        DEBUG_LOG("El volum és nul. No pot estar carregant-se.");
        return false;
    }

    return m_volumesLoading.contains(volume->getIdentifier().getValue());
}

void VolumeReaderJobFactory::cancelLoadingAndDeleteVolume(Volume *volume)
{
    if (!volume)
    {
        DEBUG_LOG("El volum és nul. No es pot fer cancel de la càrrega ni esborrar.");
        return;
    }

    if (this->isVolumeLoading(volume))
    {
        int id = volume->getIdentifier().getValue();
        DEBUG_LOG(QString("Volume %1 isLoading, trying dequeue").arg(id));
        ThreadWeaver::JobPointer job = this->getVolumeReaderJob(volume);
        ThreadWeaver::Queue *queue = this->getWeaverInstance();
        if (queue->dequeue(job))
        {
            delete volume;
            m_volumesLoading.remove(id);
            m_volumeRequesters.remove(id);
        }
        else
        {
            DEBUG_LOG(QString("Volume %1 cannot be dequeued, requesting abort and delete").arg(volume->getIdentifier().getValue()));
            
            
            connect(job.staticCast<VolumeReaderJob>().data(), SIGNAL(done(ThreadWeaver::JobPointer)), volume, SLOT(deleteLater()));
            job->requestAbort();
        }
    }
    else
    {
        delete volume;
    }
}

ThreadWeaver::Queue* VolumeReaderJobFactory::getWeaverInstance() const
{
    
    return ThreadWeaver::Queue::instance();
}

QSharedPointer<VolumeReaderJob> VolumeReaderJobFactory::getVolumeReaderJob(Volume *volume) const
{
    if (this->isVolumeLoading(volume))
    {
        return m_volumesLoading.value(volume->getIdentifier().getValue());
    }
    else
    {
        return QSharedPointer<VolumeReaderJob>();
    }
}

} 
