#ifndef DVIEW_WINDOWLEVELLEFTTOOL_H
#define DVIEW_WINDOWLEVELLEFTTOOL_H

#include "windowleveltool.h"

namespace dview {

 
                                                                                                                                             
  
class WindowLevelLeftTool : public WindowLevelTool
{

    Q_OBJECT

public:

    explicit WindowLevelLeftTool(QViewer *viewer, QObject *parent = nullptr);

    void handleEvent(unsigned long eventID) override;

};

} 

#endif 
