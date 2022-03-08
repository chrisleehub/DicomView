#ifndef DVIEW_VOLUMEREADERMANAGER_H
#define DVIEW_VOLUMEREADERMANAGER_H

#include <QObject>

#include <QHash>

namespace dview {

class Volume;
class VolumeReaderJob;


class VolumeReaderManager : public QObject
{
    Q_OBJECT
public:
    VolumeReaderManager(QObject *parent = 0);
    ~VolumeReaderManager();

    
    void readVolume(Volume *volume);

    
    void readVolumes(const QList<Volume *> &volumes);

    
    void cancelReading();

    
    bool isReading();

    
    bool readingSuccess();

    
    Volume *getVolume();
    QList<Volume *> getVolumes();

    
    QString getLastErrorMessageToUser();

signals:
    
    void progress(int progress);
    
    void readingFinished();

private slots:
    
    void updateProgress(void *requester, Volume *volume, int progressValue);
    
    void jobFinished(void *requester, VolumeReaderJob *job);

private:
    
    void initialize();

private:
    
    QHash<Volume*, int> m_volumesProgress;

    
    QList<Volume*> m_volumes;

    
    int m_success;

    
    QString m_lastError;

    
    int m_numberOfFinishedJobs;
};

} 

#endif 
