#ifndef DVIEWABORTRENDERCOMMAND_H
#define DVIEWABORTRENDERCOMMAND_H

#include <vtkCommand.h>

namespace dview {

 
                              
   
class AbortRenderCommand : public vtkCommand {

public:
    static AbortRenderCommand* New();
    virtual void Execute(vtkObject *caller, unsigned long eventId, void *callData);

protected:
    AbortRenderCommand();
    ~AbortRenderCommand();

};

}

#endif
