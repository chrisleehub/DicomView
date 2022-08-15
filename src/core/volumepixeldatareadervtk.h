#ifndef VOLUMEPIXELDATAREADERVTK_H
#define VOLUMEPIXELDATAREADERVTK_H

#include "volumepixeldatareader.h"

class vtkImageReader2;

namespace dview {

 
                                                                                      
  
class VolumePixelDataReaderVtk : public VolumePixelDataReader {

    Q_OBJECT

public:
    explicit VolumePixelDataReaderVtk(QObject *parent = nullptr);
    virtual ~VolumePixelDataReaderVtk();

    
    int read(const QStringList &filenames) override;

    
    void requestAbort() override;

private slots:
    
    void progressSlot();

private:
    
    vtkImageReader2 *m_reader;
    
    bool m_abortRequested;

};

} 

#endif 
