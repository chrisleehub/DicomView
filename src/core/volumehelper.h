#ifndef DVIEWVOLUMEHELPER_H
#define DVIEWVOLUMEHELPER_H

namespace dview {

class Patient;
class Volume;

 
                                        
  
class VolumeHelper {
public:
    VolumeHelper() = delete;

    
    static bool isPrimaryCT(Volume *volume);

    
    static bool isPrimaryPET(Volume *volume);

    
    static bool isPrimaryNM(Volume *volume);

    
    static void generatePatientVolumes(Patient *patient);

};

} 

#endif
