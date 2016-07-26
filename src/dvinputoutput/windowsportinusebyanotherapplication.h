#ifndef DVIEWWINDOWSPORTINUSEBYANOTHERAPPLICATION_H
#define DVIEWWINDOWSPORTINUSEBYANOTHERAPPLICATION_H

#include "portinusebyanotherapplication.h"


#include <windows.h>
#include <tcpmib.h>

namespace dview {

 
                                                                                                                    
   
class WindowsPortInUseByAnotherApplication : public PortInUseByAnotherApplication {
public:
    WindowsPortInUseByAnotherApplication();
    ~WindowsPortInUseByAnotherApplication();

    bool isPortInUseByAnotherApplication(int port, bool &error);

protected:
    PMIB_TCPTABLE_OWNER_MODULE getTCPTables();
};

}  

#endif
