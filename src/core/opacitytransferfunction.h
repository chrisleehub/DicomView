#ifndef OPACITYTRANSFERFUNCTION_H
#define OPACITYTRANSFERFUNCTION_H

#include "transferfunctiontemplate.h"

class QVariant;
class vtkPiecewiseFunction;

namespace dview {

 
                                                                                                                                                        
                                                 
                                                                                                                                             
                                               
   
class OpacityTransferFunction : public TransferFunctionTemplate<double> {

public:
    
    OpacityTransferFunction();
    OpacityTransferFunction(const OpacityTransferFunction &opacityTransferFunction);
    ~OpacityTransferFunction();

    OpacityTransferFunction& operator =(const OpacityTransferFunction &opacityTransferFunction);

    
    vtkPiecewiseFunction* vtkOpacityTransferFunction() const;

    
    QString toString() const;

    
    QVariant toVariant() const;
    
    static OpacityTransferFunction fromVariant(const QVariant &variant);

private:
    
    
    mutable vtkPiecewiseFunction *m_vtkOpacityTransferFunction;

};

} 

#endif 
