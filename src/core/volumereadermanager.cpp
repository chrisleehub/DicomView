#include "volumereadermanager.h"

#include "volume.h"
#include "volumereaderjob.h"
#include "volumereaderjobfactory.h"

namespace dview {

VolumeReaderManager::VolumeReaderManager(QObject *parent) :
    QObject(parent)
{
}

VolumeReaderManager::~VolumeReaderManager()
{
    cancelReading();
}

void VolumeReaderManager::initialize()
{
    m_volumesProgress.clear();
    m_volumes.clear();
    m_success = true;
    m_lastError = "";
    m_numberOfFinishedJobs = 0;
}

void VolumeReaderManager::readVolume(Volume *volume)
{
    QList<Volume*> volumes;
    volumes << volume;

    readVolumes(volumes);
}

void VolumeReaderManager::readVolumes(const QList<Volume*> &volumes)
{
    initialize();
    VolumeReaderJobFactory *volumeReaderFactory = VolumeReaderJobFactory::instance();

    connect(volumeReaderFactory, &VolumeReaderJobFactory::volumeReadingProgress, this, &VolumeReaderManager::updateProgress);
    connect(volumeReaderFactory, &VolumeReaderJobFactory::volumeReadingFinished, this, &VolumeReaderManager::jobFinished);

    foreach (Volume *volume, volumes)
    {
        m_volumesProgress.insert(volume, 0);
        m_volumes.append(volume);
        volumeReaderFactory->read(this, volume);
    }
}

void VolumeReaderManager::cancelReading()
{
    VolumeReaderJobFactory *volumeReaderFactory = VolumeReaderJobFactory::instance();

    foreach (Volume *volume, m_volumes)
    {
        volumeReaderFactory->cancelRead(this, volume);
    }

    disconnect(volumeReaderFactory, nullptr, this, nullptr); 
    initialize();
}

bool VolumeReaderManager::readingSuccess()
{
    return m_success;
}

Volume* VolumeReaderManager::getVolume()
{
    return m_volumes.first();
}

QList<Volume*> VolumeReaderManager::getVolumes()
{
    return m_volumes;
}

QString VolumeReaderManager::getLastErrorMessageToUser()
{
    
    return m_lastError;
}

bool VolumeReaderManager::isReading()
{
    return m_numberOfFinishedJobs < m_volumesProgress.size();
}

void VolumeReaderManager::updateProgress(void *requester, Volume *volume, int progressValue)
{
    if (requester == this && m_volumes.contains(volume))    
    {
        m_volumesProgress[volume] = progressValue;
        int currentProgress = 0;

        foreach (int volumeProgressValue, m_volumesProgress)
        {
            currentProgress += volumeProgressValue;
        }

        currentProgress /= m_volumesProgress.size();
        emit progress(currentProgress);
    }
}

void VolumeReaderManager::jobFinished(void *requester, VolumeReaderJob *job)
{
    if (requester == this && m_volumes.contains(job->getVolume()))  
    {
        m_success &= job->success();

        if (!m_success)
        {
            m_lastError = job->getLastErrorMessageToUser();
        }

        m_numberOfFinishedJobs++;

        if (!isReading())
        {
            emit readingFinished();
            disconnect(VolumeReaderJobFactory::instance(), nullptr, this, nullptr); 
        }
    }
}

} 
