#ifndef DVIEWASYNCHRONOUSVOLUMEREADER_H
#define DVIEWASYNCHRONOUSVOLUMEREADER_H

#include <QObject>
#include "singleton.h"

#include <QHash>

#include <ThreadWeaver/ResourceRestrictionPolicy>

namespace ThreadWeaver {
class Job;
class Queue;
}

namespace dview {

class Identifier;
class VolumeReaderJob;
class Volume;

 
                                                                     
                                                                                                    
                                                                                         
                                                                                 
   

class VolumeReaderJobFactory : public QObject, public SingletonPointer<VolumeReaderJobFactory> {
Q_OBJECT
public:
    
    
    void read(void *requester, Volume *volume);

    
    void cancelRead(void *requester, Volume *volume);
    

    
    
    void cancelLoadingAndDeleteVolume(Volume *volume);

signals:
    
    void volumeReadingProgress(void *requester, Volume *volume, int progress);
    
    
    void volumeReadingFinished(void *requester, VolumeReaderJob *job);

protected:
    friend class SingletonPointer<VolumeReaderJobFactory>;
    explicit VolumeReaderJobFactory(QObject *parent = 0);
    ~VolumeReaderJobFactory();

private slots:
    
    void onJobProgress(ThreadWeaver::JobPointer job, int progress);
    
    void onJobDone(ThreadWeaver::JobPointer job);

private:
    
    bool isVolumeLoading(Volume *volume) const;

    
    ThreadWeaver::Queue* getWeaverInstance() const;

    
    QSharedPointer<VolumeReaderJob> getVolumeReaderJob(Volume *volume) const;

    
    
    void assignResourceRestrictionPolicy(VolumeReaderJob *volumeReaderJob);

private:
    
    QHash<int, QSharedPointer<VolumeReaderJob> > m_volumesLoading;
    
    QMultiHash<int, void*> m_volumeRequesters;
    ThreadWeaver::ResourceRestrictionPolicy m_resourceRestrictionPolicy;
};

} 

#endif 
