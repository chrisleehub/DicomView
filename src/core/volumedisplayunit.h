// note: reviewed
﻿#ifndef VOLUMEDISPLAYUNIT_H
#define VOLUMEDISPLAYUNIT_H

#include <QObject>

#include "voilut.h"

#include <vtkSystemIncludes.h>

class vtkCamera;
class vtkImageData;
class vtkImageSlice;
class vtkImageStack;
class vtkPropPicker;

namespace dview {

class Image;
class ImagePipeline;
class OrthogonalPlane;
class SliceHandler;
class SliceOrientedVolumePixelData;
class Volume;
class VoiLutPresetsToolData;
class VolumePixelData;
class VtkImageResliceMapper2;

 
                                                                                                              
                                                                                                                                                               
                              
  
class VolumeDisplayUnit : public QObject {

    Q_OBJECT

public:
    
    enum SlabProjectionMode { Max = VTK_IMAGE_SLAB_MAX, Min = VTK_IMAGE_SLAB_MIN, Mean = VTK_IMAGE_SLAB_MEAN                            };
                                                                                                            

    VolumeDisplayUnit(QObject *parent = nullptr);
    virtual ~VolumeDisplayUnit();

    
    Volume* getVolume() const;
    
    void setVolume(Volume *volume);

    
    VoiLutPresetsToolData* getVoiLutData() const;
    
    void setVoiLutData(VoiLutPresetsToolData *voiLutData);

    
    ImagePipeline* getImagePipeline() const;

    
    vtkImageSlice* getImageSlice() const;

    
    vtkImageStack* getImageStack() const;

    
    vtkPropPicker* getImagePointPicker();
    
    
    const OrthogonalPlane& getViewPlane() const;
    
    void setViewPlane(const OrthogonalPlane &viewPlane);

    
    double getCurrentSpacingBetweenSlices() const;
    
    
    double getCurrentDisplayedImageDepth() const;
    
    
    SliceOrientedVolumePixelData getCurrentPixelData();

    
    void restoreRenderingQuality();
    
    
    
    Image* getCurrentDisplayedImage() const;

    
    virtual void updateImageSlice(vtkCamera *camera);

    
    void updateCurrentImageDefaultPresets();

    
    void setVoiLut(const VoiLut &voiLut);
    
    void setCurrentVoiLutPreset(const VoiLut &voiLut);

    
    void setTransferFunction(const TransferFunction &transferFunction);
    
    const TransferFunction& getTransferFunction() const;
    
    void clearTransferFunction();

    
    int getSlice() const;
    
    void setSlice(int slice);

    
    int getMinimumSlice() const;
    
    int getMaximumSlice() const;

    
    int getNumberOfSlices() const;

    
    int getPhase() const;
    
    void setPhase(int phase);

    
    int getNumberOfPhases() const;

    
    double getSlabThickness() const;
    
    void setSlabThickness(double thickness);

    
    double getMaximumSlabThickness() const;

    
    bool isThickSlabActive() const;

    
    
    
    double getSliceThickness() const;

    
    void setSlabProjectionMode(SlabProjectionMode mode);

    
    void setShutterData(vtkImageData *shutterData);

    
    bool isVisible() const;
    
    void setVisible(bool visible);

    
    void setOpacity(double opacity);

signals:
    
    void imageStackChanged();

protected:
    
    Volume *m_volume;

    
    vtkImageSlice *m_imageSlice;

    
    VtkImageResliceMapper2 *m_mapper;

    
    SliceHandler *m_sliceHandler;

private:
    
    void resetThickSlab();

    void setupPicker();

    
    void applyVoiLut();
    
    void applyTransferFunction();

private:
    
    ImagePipeline *m_imagePipeline;

    
    vtkImageSlice *m_shutterImageSlice;
    
    vtkImageStack *m_imageStack;

    
    vtkPropPicker *m_imagePointPicker;

    
    VoiLutPresetsToolData *m_voiLutData;

    
    VoiLut m_voiLut;

    
    TransferFunction m_transferFunction;

    
    VolumePixelData *m_auxiliarCurrentVolumePixelData;

};

}

#endif
