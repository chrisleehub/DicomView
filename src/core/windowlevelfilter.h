#ifndef WINDOWLEVELFILTER_H
#define WINDOWLEVELFILTER_H

#include "filter.h"

class vtkImageData;
class vtkImageMapToWindowLevelColors3;

namespace dview {

class TransferFunction;
class WindowLevel;


class WindowLevelFilter : public Filter {

public:
    WindowLevelFilter();
    virtual ~WindowLevelFilter();

    
    void setInput(vtkImageData *input);
    
    void setInput(FilterOutput input);

    
    void setWindowLevel(const WindowLevel &windowLevel);
    
    void setWindowLevel(double window, double level);

    
    void setWindow(double window);
    
    double getWindow() const;

    
    void setLevel(double level);
    
    double getLevel() const;

    
    void setTransferFunction(const TransferFunction &transferFunction);
    
    void clearTransferFunction();

private:
    
    virtual vtkAlgorithm* getVtkAlgorithm() const;

private:
    vtkImageMapToWindowLevelColors3* m_filter;

};

}

#endif
