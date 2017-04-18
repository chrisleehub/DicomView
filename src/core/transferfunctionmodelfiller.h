#ifndef TRANSFERFUNCTIONMODELFILLER_H
#define TRANSFERFUNCTIONMODELFILLER_H

namespace dview {

class TransferFunctionModel;

 
                                                                                                          
   
class TransferFunctionModelFiller {

public:
    
    void addEmptyTransferFunction(TransferFunctionModel *model) const;

    
    void removeEmptyTransferFunction(TransferFunctionModel *model) const;

    
    void add2DTransferFunctions(TransferFunctionModel *model) const;

};

}

#endif
