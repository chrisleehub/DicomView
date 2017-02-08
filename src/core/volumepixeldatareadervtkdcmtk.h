#ifndef VOLUMEPIXELDATAREADERVTKDCMTK_H
#define VOLUMEPIXELDATAREADERVTKDCMTK_H

#include "volumepixeldatareader.h"

class vtkEventQtSlotConnect;

namespace dview {

class VtkDcmtkImageReader;

 
                                                                  
   
class VolumePixelDataReaderVTKDCMTK : public VolumePixelDataReader {

    Q_OBJECT

public:

    VolumePixelDataReaderVTKDCMTK(QObject *parent = 0);
    ~VolumePixelDataReaderVTKDCMTK();

    
    virtual int read(const QStringList &filenames);

    
    virtual void requestAbort();

private slots:

    
    void progressSlot();

private:

    
    VtkDcmtkImageReader *m_reader;
    
    vtkEventQtSlotConnect *m_vtkQtConnections;
    
    bool m_abortRequested;

};

} 

#endif 
