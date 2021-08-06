#ifndef DVIEWVOLUMEREADERJOB_H
#define DVIEWVOLUMEREADERJOB_H

#include <ThreadWeaver/Job>

#include "identifier.h"

namespace dview {

class Volume;
class VolumeReader;

 
                                                                                                        
                  
   
class VolumeReaderJob : public QObject, public ThreadWeaver::Job {
Q_OBJECT
public:
    
    VolumeReaderJob(Volume *volume, QObject *parent = 0);
    virtual ~VolumeReaderJob();

    
    
    virtual void requestAbort();

    
    bool success() const;

    
    
    
    
    QString getLastErrorMessageToUser() const;

    
    Volume* getVolume() const;
    
    const Identifier& getVolumeIdentifier() const;

signals:
    
    void progress(ThreadWeaver::JobPointer, int progress);
    void done(ThreadWeaver::JobPointer);

protected:
    
    virtual void run(ThreadWeaver::JobPointer self, ThreadWeaver::Thread *thread);
    virtual void defaultEnd(const ThreadWeaver::JobPointer &job, ThreadWeaver::Thread *thread);

private:
    Volume *m_volumeToRead;
    VolumeReader *m_volumeReader;

    
    Identifier m_volumeIdentifier;
    bool m_volumeReadSuccessfully;
    QString m_lastErrorMessageToUser;

    
    bool m_abortRequested;

};

} 

#endif 
