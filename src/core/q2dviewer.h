#ifndef DVIEWQ2DVIEWER_H
#define DVIEWQ2DVIEWER_H

#include "qviewer.h"
#include "annotationflags.h"
#include "anatomicalplane.h"
#include "volumedisplayunit.h"

#include <QPointer>



class vtkCoordinate;
class vtkImageData;
class vtkImageSlice;

namespace dview {


class AutomaticSynchronizationTool;
class Image;
class ImageOverlay;
class Drawer;
class DrawerBitmap;
class ImagePlane;
class ImageOrientationOperationsMapper;
class VolumeReaderManager;
class QViewerCommand;
class PatientOrientation;
class BlendFilter;
class VolumeDisplayUnit;
class VolumePixelData;
class Q2DViewerAnnotationHandler;
class VolumeDisplayUnitHandlerFactory;
class GenericVolumeDisplayUnitHandler;
class TransferFunction;
class TransferFunctionModel;

 
                                          

                                                                   
                                                              
         
                                       
                           

                                                                                                                
                                                                                       
                                                                                                                            
                                        

                                                                                                                                         

                                                                                                                                                     
                                                                                                    
                                                                                                 
   
class Q2DViewer : public QViewer {
Q_OBJECT
public:
    
    enum OverlapMethod { None, Blend };

    
    enum AlignPosition { AlignCenter, AlignRight, AlignLeft };

    Q2DViewer(QWidget *parent = 0);
    ~Q2DViewer();

    
    OrthogonalPlane getView() const;

    
    OrthogonalPlane getViewOnInput(int i) const;

    Volume* getMainInput() const;

    
    Volume* getInput(int i) const;

    QList<Volume*> getInputs() const;

    int getNumberOfInputs() const;

    
    
    Drawer* getDrawer() const;

    
    virtual VoiLut getCurrentVoiLut() const;
    
    VoiLut getCurrentVoiLutInVolume(int index) const;

    
    int getCurrentSlice() const;
    int getCurrentPhase() const;

    
    int getCurrentSliceOnInput(int i) const;
    
    
    int getCurrentPhaseOnInput(int i) const;

    
    
    
    
    bool getCurrentCursorImageCoordinate(double xyz[3]);

    
    
    bool getCurrentCursorImageCoordinateOnInput(double xyz[3], int i);
    
    
    
    Image* getCurrentDisplayedImage() const;

    
    Image* getCurrentDisplayedImageOnInput(int i) const;

    
    
    
    
    
    ImagePlane* getCurrentImagePlane(bool vtkReconstructionHack = false);

    
    
    
    
    QChar getCurrentDisplayedImageLaterality() const;

    
    double getCurrentSliceThickness() const;

    
    
    PatientOrientation getCurrentDisplayedImagePatientOrientation() const;

    
    
    QString getCurrentAnatomicalPlaneLabel() const;

    
    AnatomicalPlane getCurrentAnatomicalPlane() const;

    
    double getCurrentSpacingBetweenSlices();

    
    double getCurrentDisplayedImageDepth() const;
    
    
    double getCurrentDisplayedImageDepthOnInput(int i) const;

    
    SliceOrientedVolumePixelData getCurrentPixelData();

    
    SliceOrientedVolumePixelData getCurrentPixelDataFromInput(int i);

    
    void restoreRenderingQuality();
    
    
    
    
    int getMinimumSlice() const;
    int getMaximumSlice() const;

    
    int getNumberOfSlices() const;

    
    int getNumberOfPhases() const;

    
    
    int getNumberOfPhasesFromInput(int i) const;

    
    bool hasPhases() const;

    
    bool doesInputHavePhases(int i) const;
    
    
    bool isInputVisible(int i) const;
    
    
    bool isThickSlabActive() const;
    
    
    bool isThickSlabActiveOnInput(int i) const;

    
    VolumeDisplayUnit::SlabProjectionMode getSlabProjectionMode() const;

    
    double getSlabThickness() const;

    
    double getMaximumSlabThickness() const;

    
    
    static Q2DViewer* castFromQViewer(QViewer *viewer);

    
    void setVolumeOpacity(int index, double opacity);

    
    const TransferFunction& getVolumeTransferFunction(int index) const;
    
    void setVolumeTransferFunction(int index, const TransferFunction &transferFunction);
    
    void clearVolumeTransferFunction(int index);

    
    vtkImageSlice* getImageProp() const;

    
    
    bool canShowDisplayShutter() const;

    
    
    
    
    
    
    void putCoordinateInCurrentImageBounds(double xyz[3]);

    
    
    
    
    
    
    void projectDICOMPointToCurrentDisplayedImage(const double pointToProject[3], double projectedPoint[3], bool vtkReconstructionHack = false);

    bool getDicomWorldCoordinates(const double xyz[3], double dicomWorldPosition[4]);

    
    void setOverlayInput(Volume *volume);
    Volume* getOverlayInput();

    
    void updateOverlay();

    
    
    void setOverlayOpacity(double opacity);

    
    const TransferFunction& getTransferFunction() const;

    
    TransferFunctionModel* getTransferFunctionModel() const;

    
    virtual QString getInputIdentifier() const;

    
    bool containsVolume(const Volume *volume) const;

    
    int indexOfVolume(const Volume *volume) const;

    
    VoiLutPresetsToolData* getVoiLutDataForVolume(int index) const;

    
    int getFusionBalance() const;

    
    void absolutePan(double motionVector[3]);

    
    void setAutomaticSynchronizationTool(AutomaticSynchronizationTool *tool);

public slots:
    virtual void setInput(Volume *volume);

    
    
    
    void setInputAsynchronously(Volume *volume, QViewerCommand *inputFinishedCommand = 0);
    void setInputAsynchronously(const QList<Volume*> &volumes, QViewerCommand *inputFinishedCommand = 0);

    void resetView(const OrthogonalPlane &view);

    void resetView(const AnatomicalPlane &anatomicalPlane);

    
    void restore();

    
    void clearViewer();

    
    void invertVoiLut();

    
    void setSlice(int value);

    
    void setPhase(int value);
    
    void setPhaseInVolume(int index, int phase);

    
    void setOverlapMethod(OverlapMethod method);

    
    void enableAnnotation(AnnotationFlags annotation, bool enable = true);
    void removeAnnotation(AnnotationFlags annotation);

    
    virtual void setVoiLut(const VoiLut &voiLut);
    
    void setVoiLutInVolume(int index, const VoiLut &voiLut);

    
    void setTransferFunction(const TransferFunction &transferFunction);
    
    void clearTransferFunction();

    
    
    void setSeedPosition(double pos[3]);

    
    
    void rotateClockWise(int times = 1);

    
    
    void rotateCounterClockWise(int times = 1);

    
    void horizontalFlip();
    void verticalFlip();

    

    
    void setSlabProjectionMode(VolumeDisplayUnit::SlabProjectionMode projectionMode);
    
    void setSlabProjectionModeInVolume(int index, VolumeDisplayUnit::SlabProjectionMode slabProjectionMode);

    
    void setSlabThickness(double thickness);
    
    void setSlabThicknessInVolume(int index, double thickness);

    
    void disableThickSlab();

    
    void alignLeft();
    void alignRight();

    
    void setAlignPosition(AlignPosition alignPosition);

    
    
    
    void setImageOrientation(const PatientOrientation &desiredPatientOrientation);

    
    void showImageOverlays(bool enable);

    
    void showDisplayShutters(bool enable);

    
    void setFusionBalance(int balance);

signals:
    
    void sliceChanged(int);

    
    void phaseChanged(int);

    
    void viewChanged(int);

    
    void imageOrientationChanged(const PatientOrientation &orientation);
    
    
    
    void seedPositionChanged(double x, double y, double z);

    
    void slabProjectionModeChanged(VolumeDisplayUnit::SlabProjectionMode slabProjectionMode);

    
    
    void slabThicknessChanged(double thickness);

    
    void overlayChanged();
    void overlayModified();

    
    void restored();

    
    void newVolumesRendered();

protected:
    
    virtual void resizeEvent(QResizeEvent *resize);

    void getCurrentRenderedItemBounds(double bounds[6]);

    void setDefaultOrientation(const AnatomicalPlane &anatomicalPlane);

    
    virtual OrthogonalPlane getCurrentViewPlane() const;

    
    virtual void setCurrentViewPlane(const OrthogonalPlane &viewPlane);

private:
    
    
    void updatePreferredImageOrientation();

    
    void initializeCamera();

    
    void initializeDummyDisplayUnit();

    
    void addImageActors();
    void removeImageActors();
    
    
    void updateImageSlices();

    
    void printVolumeInformation();

    
    void updateShutterPipeline();

    
    void updateDisplayShutterMask();

    
    void resetCamera();

    
    
    void rotate(int times);

    
    void setFlip(bool flip);
    
    
    void applyImageOrientationChanges();
    
    
    void loadVolumeAsynchronously(Volume *volume);
    void loadVolumesAsynchronously(const QList<Volume *> &volumes);

    
    Volume* getDummyVolumeFromVolume(Volume *volume);

    
    void setInputFinishedCommand(QViewerCommand *command);

    
    void deleteInputFinishedCommand();

    
    void executeInputFinishedCommand();

    
    void updateCurrentImageDefaultPresetsInAllInputsOnOriginalAcquisitionPlane();

    
    void setNewVolumesAndExecuteCommand(const QList<Volume*> &volumes);

    
    void removeViewerBitmaps();
    
    
    void loadOverlays(Volume *volume);

    
    enum SliceDimension { SpatialDimension, TemporalDimension };
    
    void updateSliceToDisplay(int value, SliceDimension dimension);

    
    void updateSecondaryVolumesSlices();

    
    VolumeDisplayUnit* getDisplayUnit(int index) const;
    VolumeDisplayUnit* getMainDisplayUnit() const;

    
    QList<VolumeDisplayUnit*> getDisplayUnits() const;

private slots:
    
    void updateCamera();

    
    
    
    virtual void setInputAndRender(Volume *volume);
    void setInputAndRender(const QList<Volume*> &volumes);

    
    
    void setNewVolumes(const QList<Volume*> &volumes, bool setViewerStatusToVisualizingVolume = true);

    void volumeReaderJobFinished();

protected:
    
    Volume *m_overlayVolume;

    
    BlendFilter* m_blender;

    
    double m_overlayOpacity;

private:
    
    static const QString OverlaysDrawerGroup;

    
    static const QString DummyVolumeObjectName;

    
    OverlapMethod m_overlapMethod;

    
    int m_rotateFactor;

    
    bool m_applyFlip;

    
    bool m_isImageFlipped;

    
    Drawer *m_drawer;

    
    VolumeDisplayUnit::SlabProjectionMode m_slabProjectionMode;

    
    ImageOrientationOperationsMapper *m_imageOrientationOperationsMapper;

    
    AlignPosition m_alignPosition;

    
    VolumeReaderManager *m_volumeReaderManager;

    QViewerCommand *m_inputFinishedCommand;

    
    QList<DrawerBitmap*> m_viewerBitmaps;

    
    bool m_overlaysAreEnabled;
    
    
    bool m_showDisplayShutters;

    
    VolumeDisplayUnitHandlerFactory *m_displayUnitsFactory;

    
    VolumeDisplayUnit *m_dummyDisplayUnit;
    
    
    QSharedPointer<GenericVolumeDisplayUnitHandler> m_displayUnitsHandler;

    
    Q2DViewerAnnotationHandler *m_annotationsHandler;

    
    int m_fusionBalance;

    
    AutomaticSynchronizationTool *m_automaticSynchronizationTool;   

};

};  

#endif
