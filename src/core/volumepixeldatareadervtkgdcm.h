#ifndef DVIEWVOLUMEPIXELDATAREADERVTKGDCM_H
#define DVIEWVOLUMEPIXELDATAREADERVTKGDCM_H

#include "volumepixeldatareader.h"

class vtkGDCMImageReader;
class vtkEventQtSlotConnect;

namespace dview {

 
                                        
                                                                      
   
class VolumePixelDataReaderVTKGDCM : public VolumePixelDataReader {
Q_OBJECT
public:
    VolumePixelDataReaderVTKGDCM(QObject *parent = 0);
    ~VolumePixelDataReaderVTKGDCM();

    int read(const QStringList &filenames);

    virtual void requestAbort();

private:
    
    
    
    void applyColorProcessing();

    
    void printDebugInfo();

private slots:
    
    void slotProgress();

private:
    
    vtkGDCMImageReader *m_vtkGDCMReader;
    vtkEventQtSlotConnect *m_vtkQtConnections;
    
    bool m_abortRequested;
};

} 

#endif
