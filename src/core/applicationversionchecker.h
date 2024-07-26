// note: reviewed
﻿#ifndef DVIEWAPPLICATIONVERSIONCHECKER_H
#define DVIEWAPPLICATIONVERSIONCHECKER_H

class QString;

namespace dview {

 
                                                                                                      
  
class ApplicationVersionChecker {

public:
    
    
    static void checkAndShowReleaseNotes();

    
    static void showLocalReleaseNotes();

    
    static void setCheckVersionInterval(int days);

    
    static bool isNewerVersion(const QString &currentVersion, const QString &oldVersion);

};

} 

#endif 
