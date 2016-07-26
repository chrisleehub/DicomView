#ifndef DVIEW_LOGGINGOUTPUTWINDOW_H
#define DVIEW_LOGGINGOUTPUTWINDOW_H

#include <vtkOutputWindow.h>

namespace dview {

 
                                                                                                     
  
                                                                                                      
  
class LoggingOutputWindow : public vtkOutputWindow {

public:

    static LoggingOutputWindow* New();

    virtual void DisplayText(const char*);
    virtual void DisplayErrorText(const char*);
    virtual void DisplayWarningText(const char*);
    virtual void DisplayGenericWarningText(const char*);
    virtual void DisplayDebugText(const char*);

protected:
    
    LoggingOutputWindow();
    virtual ~LoggingOutputWindow();

private:

    LoggingOutputWindow(const LoggingOutputWindow&);    
    void operator=(const LoggingOutputWindow&);         

};

}

#endif
