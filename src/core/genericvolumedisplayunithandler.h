#ifndef DVIEWGENERICVOLUMEDISPLAYUNITHANDLER_H
#define DVIEWGENERICVOLUMEDISPLAYUNITHANDLER_H

#include <QObject>

class vtkImageSlice;
class vtkImageStack;

namespace dview {

class TransferFunctionModel;
class Volume;
class VolumeDisplayUnit;

 
                                                               
                                                                              
                                                                                      
                                                                                                               
                                                                                                                                
                                                                                                                            
                                                                                                                                               
                                                                                  
  
class GenericVolumeDisplayUnitHandler : public QObject {

    Q_OBJECT

public:
    GenericVolumeDisplayUnitHandler(QObject *parent = nullptr);
    virtual ~GenericVolumeDisplayUnitHandler();

    
    void setInput(Volume *input);

    
    
    void setInputs(QList<Volume*> inputs);

    
    bool hasInput() const;

    
    int getNumberOfInputs() const;

    VolumeDisplayUnit* getMainVolumeDisplayUnit() const;
    VolumeDisplayUnit* getVolumeDisplayUnit(int i) const;
    QList<VolumeDisplayUnit*> getVolumeDisplayUnitList() const;

    
    virtual int getMaximumNumberOfInputs() const;

    
    virtual vtkImageSlice* getImageProp() const;

    
    TransferFunctionModel* getTransferFunctionModel() const;

protected:
    
    
    virtual void setupDefaultTransferFunctions(){};

    
    virtual void updateMainDisplayUnitIndex(){};

private:
    
    void removeDisplayUnits();

    
    void addDisplayUnit(Volume *input);

    
    
    void addImageSliceToStack(vtkImageSlice *imageSlice);

    
    
    void removeImageSliceFromStack(vtkImageSlice *imageSlice);

    
    void setupDisplayUnits();

    
    void updateLayerNumbers();

    
    void setupDefaultOpacities();

    
    void initializeTransferFunctions();

private slots:
    
    void rebuildImageStack();

protected:
    
    QList<VolumeDisplayUnit*> m_displayUnits;

    
    vtkImageStack *m_imageStack;

    
    TransferFunctionModel *m_transferFunctionModel;
};

} 

#endif
