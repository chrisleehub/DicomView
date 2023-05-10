#include "volumereaderjob.h"

#include "volumereader.h"
#include "volume.h"
#include "logging.h"

namespace dview {

VolumeReaderJob::VolumeReaderJob(Volume *volume, QObject *parent)
    : QObject(parent)
{
    m_volumeToRead = volume;
    m_volumeReader = new VolumeReader();
    m_volumeIdentifier = volume->getIdentifier();
    m_volumeReadSuccessfully = false;
    m_lastErrorMessageToUser = "";
    m_abortRequested = false;
}

VolumeReaderJob::~VolumeReaderJob()
{
    DEBUG_LOG(QString("Destructor ~VolumeReaderJob pel Volume: %1").arg(m_volumeIdentifier.getValue()));
    delete m_volumeReader;
}

void VolumeReaderJob::requestAbort()
{
    m_abortRequested = true;
    m_volumeReader->requestAbort();
    DEBUG_LOG(QString("requestAbort to Volume: %1 done").arg(m_volumeIdentifier.getValue()));
}

bool VolumeReaderJob::success() const
{
    return m_volumeReadSuccessfully && !m_abortRequested;
}

QString VolumeReaderJob::getLastErrorMessageToUser() const
{
    return m_lastErrorMessageToUser;
}

Volume* VolumeReaderJob::getVolume() const
{
    return m_volumeToRead;
}

const Identifier& VolumeReaderJob::getVolumeIdentifier() const
{
    return m_volumeIdentifier;
}

void VolumeReaderJob::run(ThreadWeaver::JobPointer self, ThreadWeaver::Thread *thread)
{
    Q_UNUSED(thread)

    Q_ASSERT(m_volumeToRead);

    DEBUG_LOG(QString("VolumeReaderJob::run() with Volume: %1").arg(m_volumeIdentifier.getValue()));

    auto connection = connect(m_volumeReader, &VolumeReader::progress, [=](int value) {
        emit progress(self, value);
    });
    m_volumeReadSuccessfully = m_volumeReader->readWithoutShowingError(m_volumeToRead);
    disconnect(connection); 
    m_lastErrorMessageToUser = m_volumeReader->getLastErrorMessageToUser();

    DEBUG_LOG(QString("End VolumeReaderJob::run() with Volume: %1 and result %2").arg(m_volumeIdentifier.getValue()).arg(m_volumeReadSuccessfully));
    if (!m_volumeReadSuccessfully)
    {
        DEBUG_LOG(QString("                          Error Volume: %1: %2").arg(m_volumeIdentifier.getValue()).arg(m_lastErrorMessageToUser));
    }
}

void VolumeReaderJob::defaultEnd(const ThreadWeaver::JobPointer &job, ThreadWeaver::Thread *thread)
{
    emit done(job);

    Job::defaultEnd(job, thread);
}

} 
