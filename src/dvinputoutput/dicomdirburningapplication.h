#ifndef DVIEWDICOMDIRBURNINGAPPLICATION_H
#define DVIEWDICOMDIRBURNINGAPPLICATION_H

#include <QString>


#include "createdicomdir.h"

namespace dview {

 
                                                                
   
class DICOMDIRBurningApplication {

public:
    enum DICOMDIRBurningApplicationError { IsoPathNotFound, BurnApplicationPathNotFound, InternalError };

    DICOMDIRBurningApplication();
    DICOMDIRBurningApplication(const QString &isoPath, const CreateDicomdir::recordDeviceDicomDir &currentDevice);
    ~DICOMDIRBurningApplication();

    
    void setIsoPath(const QString &isoPath);

    
    QString getIsoPath() const;

    
    void setCurrentDevice(const CreateDicomdir::recordDeviceDicomDir &currentDevice);

    
    CreateDicomdir::recordDeviceDicomDir getCurrentDevice() const;

    
    QString getLastErrorDescription() const;

    
    DICOMDIRBurningApplicationError getLastError() const;

    
    
    bool burnIsoImageFile();

private:
    
    QString m_isoPath;

    
    CreateDicomdir::recordDeviceDicomDir m_currentDevice;

    
    QString m_lastErrorDescription;

    
    DICOMDIRBurningApplicationError m_lastError;
};

}

#endif
