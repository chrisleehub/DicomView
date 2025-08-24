// note: reviewed
﻿#ifndef HARDDISKINFORMATION_H
#define HARDDISKINFORMATION_H

#include <QString>

namespace dview {

 
                                                                                                                                                                  
                                                                                                                                                   
                                                                                                                                                                  
                                                                
   
class HardDiskInformation {
public:
    
    HardDiskInformation();

    
    ~HardDiskInformation();

    
    
    
    
    
    
    
    
    quint64 getTotalNumberOfBytes(const QString &path);

    
    
    
    
    
    
    
    
    
    quint64 getNumberOfFreeBytes(const QString &path);

    
    
    
    
    quint64 getTotalNumberOfMBytes(const QString &path);

    
    
    
    
    quint64 getNumberOfFreeMBytes(const QString &path);

    
    static qint64 getDirectorySizeInBytes(const QString &directoryPath);

private:
    quint64 getTotalBytesPlataformEspecific(const QString &path);
    quint64 getFreeBytesPlataformEspecific(const QString &path);

    
    void logLastError(const QString &additionalInformation);

};

};  

#endif
