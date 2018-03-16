#ifndef DVIEWQ3DVIEWER_H
#define DVIEWQ3DVIEWER_H

#include "qviewer.h"

#include "transferfunction.h"

class vtkActor;
class vtkImageData;
class vtkImageMarchingCubes;
class vtkPlanes;
class vtkSmartVolumeMapper;
class vtkVolume;
class vtkVolumeProperty;

namespace dview {

class Q3DOrientationMarker;
class Volume;

 
                                                                                 
  
class Q3DViewer : public QViewer {

    Q_OBJECT

public:
    
    enum class BlendMode { Composite, MaximumIntensity, MinimumIntensity, AverageIntensity, Additive, Isosurface };
    
    enum class RenderMode { SmartRayCasting, CpuRayCasting, GpuRayCasting };
    
    enum class InterpolationMode { NearestNeighbor, Linear, Cubic };

    
    
    static Q3DViewer* castFromQViewer(QViewer *viewer);

    explicit Q3DViewer(QWidget *parent = nullptr);
    ~Q3DViewer();

    
    VoiLut getCurrentVoiLut() const override;
    
    const TransferFunction& getTransferFunction() const;

    
    void getVolumeBounds(double bounds[6]) const;

    
    void setClippingPlanes(vtkPlanes *clippingPlanes);
    
    vtkPlanes* getClippingPlanes() const;


public slots:
    void setInput(Volume* volume) override;

    
    void setBlendMode(const BlendMode &mode);
    
    void setRenderMode(const RenderMode &mode);
    
    void setInterpolationMode(const InterpolationMode &mode);

    
    
    void setIndependentComponents(bool independent);

    
    void applyCurrentRenderingMethod();

    
    void setVoiLut(const VoiLut &voiLut) override;
    
    void setTransferFunction(const TransferFunction &transferFunction);

    
    void setShading(bool on);
    void setAmbientCoefficient(double ambientCoefficient);
    void setDiffuseCoefficient(double diffuseCoefficient);
    void setSpecularCoefficient(double specularCoefficient);
    void setSpecularPower(double specularPower);

    
    void setIsoValue(int isoValue);

    
    void enableOrientationMarker(bool enable);
    void orientationMarkerOn();
    void orientationMarkerOff();

signals:
    void transferFunctionChanged();

protected:
    void getCurrentRenderedItemBounds(double bounds[6]) override;

private:
    
    bool checkInputVolume(Volume *volume);

    
    void setVolumeTransformation();

    
    
    
    void setDefaultViewForCurrentInput();

private:
    
    vtkSmartVolumeMapper *m_volumeMapper;
    
    vtkVolumeProperty *m_volumeProperty;
    
    vtkVolume *m_vtkVolume;

    
    vtkImageMarchingCubes *m_isosurfaceFilter;
    
    vtkActor *m_isosurfaceActor;

    
    Q3DOrientationMarker *m_orientationMarker;

    
    TransferFunction m_transferFunction;

    
    bool m_firstRender;

    
    bool m_canEnableShading;

    
    vtkPlanes *m_clippingPlanes;

};

}

#endif
