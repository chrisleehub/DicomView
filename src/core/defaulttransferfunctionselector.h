#ifndef DEFAULTTRANSFERFUNCTIONSELECTOR_H
#define DEFAULTTRANSFERFUNCTIONSELECTOR_H

class QString;

namespace dview {

class TransferFunctionModel;

 
                                                                                                                          
  
class DefaultTransferFunctionSelector {

public:
    
    int getDefaultTransferFunctionForPET(const TransferFunctionModel *model) const;

    
    int getDefaultTransferFunctionForPETCT(const TransferFunctionModel *model) const;

    
    int getDefaultTransferFunctionForNM(const TransferFunctionModel *model) const;

    
    int getDefaultTransferFunctionForNMCT(const TransferFunctionModel *model) const;

private:
    
    int getTransferFunctionIndexByName(const QString &name, const TransferFunctionModel *model) const;
};

}

#endif
