#ifndef DVIEWVOLUMEPIXELDATAREADER_H
#define DVIEWVOLUMEPIXELDATAREADER_H

#include <QObject>

namespace dview {

class VolumePixelData;

 
                                                                                       
                                                                                            
                                            
                                                   
   
class VolumePixelDataReader : public QObject {
Q_OBJECT
public:
    
    enum PixelDataReadError { NoError = 1, SizeMismatch, InvalidFileName, MissingFile, OutOfMemory,
                              ZeroSpacingNotAllowed, CannotReadFile, ReadAborted, UnknownError };

    VolumePixelDataReader(QObject *parent = 0);
    ~VolumePixelDataReader();

    
    void setFrameNumbers(const QList<int> &frameNumbers);

    
    
    
    
    virtual int read(const QStringList &filenames) = 0;

    
    
    
    virtual void requestAbort() = 0;

    
    VolumePixelData* getVolumePixelData();

signals:
    
    void progress(int progress);

protected:
    
    QList<int> m_frameNumbers;

    
    VolumePixelData *m_volumePixelData;

};

} 

#endif
