#ifndef DVIEWVOLUMEREADER_H
#define DVIEWVOLUMEREADER_H

#include <QObject>

#include <QQueue>
#include <QSharedPointer>

namespace dview {

class Postprocessor;
class Volume;
class VolumePixelDataReader;

 
                                                                       
                                                                                                      
   
class VolumeReader : public QObject {
Q_OBJECT
public:
    VolumeReader(QObject *parent = 0);
    ~VolumeReader();

    
    
    virtual void read(Volume *volume);

    
    
    
    bool readWithoutShowingError(Volume *volume);

    
    
    void requestAbort();

    
    
    void showMessageBoxWithLastError() const;

    
    
    QString getLastErrorMessageToUser() const;

signals:
    
    
    
    void progress(int progress);

private:
    
    void executePixelDataReader(Volume *volume);

    
    
    void logWarningLastError(const QStringList &fileList) const;

    
    void fixSpacingIssues(Volume *volume);

private:

    
    QStringList getFilesToRead(Volume *volume) const;

    
    void setUpReader(Volume *volume);

    
    void runPostprocessors(Volume *volume);

private:
    
    VolumePixelDataReader *m_volumePixelDataReader;

    
    int m_lastError;

    
    QQueue< QSharedPointer<Postprocessor> > m_postprocessorsQueue;

    
    bool m_abortRequested;

};

} 

#endif
