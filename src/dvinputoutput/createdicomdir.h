#ifndef DVIEWCREATEDICOMDIR_H
#define DVIEWCREATEDICOMDIR_H


#include "dcddirif.h"

class QString;

namespace dview {

class Status;

 
                                                                                                                                      
                                     
   
class CreateDicomdir {
public:
    enum recordDeviceDicomDir { HardDisk, CdRom, DvdRom, UsbPen };

    CreateDicomdir();
    ~CreateDicomdir();

    
    
    
    void setDevice(recordDeviceDicomDir deviceToCreateDicomdir);

    
    
    
    
    
    
    void setStrictMode(bool enabled);

    
    
    
    
    
    
    
    
    
    
    
    
    
    void setCheckTransferSyntax(bool checkTransferSyntax);

    
    
    
    Status create(QString dicomdirPath);

private:
    DicomDirInterface::E_ApplicationProfile m_optProfile;
    DicomDirInterface m_ddir;
};

}

#endif
