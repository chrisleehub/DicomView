#ifndef DVIEW_TRANSLATELEFTTOOL_H
#define DVIEW_TRANSLATELEFTTOOL_H

#include "translatetool.h"

namespace dview {

 
                                                                                                                                          
  
class TranslateLeftTool : public TranslateTool
{

    Q_OBJECT

public:

    explicit TranslateLeftTool(QViewer *viewer, QObject *parent = nullptr);
    virtual ~TranslateLeftTool() override;

    void handleEvent(unsigned long eventID) override;

};

} 

#endif 
