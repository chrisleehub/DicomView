#ifndef DVIEWPORTINUSEBYANOTHERAPPLICATION_H
#define DVIEWPORTINUSEBYANOTHERAPPLICATION_H

namespace dview {

 
                                                                                                         
   
class PortInUseByAnotherApplication {
public:
    virtual ~PortInUseByAnotherApplication();

    
    static PortInUseByAnotherApplication* newInstance();

    
    virtual bool isPortInUseByAnotherApplication(int port, bool &error);

protected:
    
    PortInUseByAnotherApplication();
};

}  

#endif
