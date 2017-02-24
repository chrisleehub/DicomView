#ifndef DVIEWQVIEWER_H
#define DVIEWQVIEWER_H

#include "orthogonalplane.h"
#include "anatomicalplane.h"
#include "vector3.h"

#include <QWidget>

#include <QList>
#include <vtkImageData.h>


class QStackedLayout;
class QVTKWidget;
class vtkCamera;
class vtkRenderer;
class vtkRenderWindow;
class vtkRenderWindowInteractor;
class vtkWindowToImageFilter;
class vtkEventQtSlotConnect;

namespace dview {


class Volume;
class Series;
class Image;
class ToolProxy;
class VoiLutPresetsToolData;
class PatientBrowserMenu;
class QViewerWorkInProgressWidget;
class VoiLut;

 
                                                          
   
class QViewer : public QWidget {
Q_OBJECT
public:
    QViewer(QWidget *parent = 0);
    ~QViewer();

    
    enum FileType { PNG, JPEG, TIFF, DICOM, PNM, META, BMP };

    
    enum ViewerStatus { NoVolumeInput, DownloadingVolume, DownloadingError, LoadingVolume, LoadingError, VisualizingVolume, VisualizingError };

    
    virtual vtkRenderWindowInteractor* getInteractor() const;

    
    virtual vtkRenderer* getRenderer() const;

    
    virtual Volume* getMainInput() const;

    
    virtual int getNumberOfInputs() const;
    
    
    bool hasInput() const;
    
    
    vtkRenderWindow* getRenderWindow() const;

    
    
    QSize getRenderWindowSize() const;

    
    
    
    QPoint getEventPosition() const;
    QPoint getLastEventPosition() const;

    QPoint getWheelAngleDelta() const;
    
    
    
    bool isActive() const;

    
    ToolProxy* getToolProxy() const;

    
    void computeDisplayToWorld(double x, double y, double z, double worldPoint[3]);
    void computeWorldToDisplay(double x, double y, double z, double displayPoint[3]);

    
    void getEventWorldCoordinate(double worldCoordinate[3]);
    void getLastEventWorldCoordinate(double worldCoordinate[3]);

    
    void grabCurrentView();

    
    
    bool saveGrabbedViews(const QString &baseName, FileType extension);

    
    int grabbedViewsCount()
    {
        return m_grabList.size();
    }

    
    void zoom(double factor, QPoint zoomCenter);

    
    void absoluteZoom(double factor, QPoint zoomCenter);

    
    
    void pan(double motionVector[3]);

    
    
    
    
    
    
    
    
    bool scaleToFit3D(double topCorner[3], double bottomCorner[3], double marginRate = 0.0);

    
    VoiLutPresetsToolData* getVoiLutData() const;
    
    void setVoiLutData(VoiLutPresetsToolData *voiLutData);

    
    
    
    void enableRendering(bool enable);

    
    PatientBrowserMenu* getPatientBrowserMenu() const;

    
    
    void setAutomaticallyLoadPatientBrowserMenuSelectedInput(bool load);

    
    
    ViewerStatus getViewerStatus() const;
    ViewerStatus getPreviousViewerStatus() const;

    
    void setViewerStatus(ViewerStatus status);

    
    virtual QString getInputIdentifier() const;

    
    double getCurrentZoomFactor();

    
    bool getCurrentFocalPoint(double focalPoint[3]);

    
    virtual VoiLut getCurrentVoiLut() const;

    
    Vector3 getViewPlaneNormal();

public slots:
    
    virtual void setInput(Volume *volume) = 0;

    
    void eventHandler(vtkObject *object, unsigned long vtkEvent, void *clientData, void *callData, vtkCommand *command);

    
    void render();

    
    
    void setActive(bool active);

    
    void clearGrabbedViews();

    
    virtual void resetView(const OrthogonalPlane &view);
    
    
    void resetView(const AnatomicalPlane &anatomicalPlane);
    virtual void resetViewToAxial();
    virtual void resetViewToSagital();
    virtual void resetViewToCoronal();
    
    
    void resetViewToAcquisitionPlane();

    
    void enableContextMenu();
    void disableContextMenu();

    
    virtual void setVoiLut(const VoiLut &voiLut);

    
    void fitRenderingIntoViewport();

signals:
    
    void eventReceived(unsigned long eventID);

    
    void volumeChanged(Volume *volume);

    
    void cameraChanged();

    
    void selected(void);

    
    void zoomChanged(double factor, QPoint zoomCenter);

    
    void panChanged(double *translation);

    
    void viewerStatusChanged();

    
    void anatomicalViewChanged(const AnatomicalPlane &anatomicalPlane);

    
    void doubleClicked();

protected:
    
    virtual void getCurrentRenderedItemBounds(double bounds[6]) = 0;

    virtual void contextMenuEvent(QContextMenuEvent *menuEvent);

    void contextMenuRelease();

    
    void updateVoiLutData();

    
    
    
    void setCameraOrientation(const OrthogonalPlane &orientation);

    
    void setCameraViewPlane(const OrthogonalPlane &viewPlane);

    
    
    bool adjustCameraScaleFactor(double factor);
    
    
    virtual void setDefaultOrientation(const AnatomicalPlane &anatomicalPlane);
    
    
    vtkCamera* getActiveCamera();

    
    
    
    
    void getRecentEventWorldCoordinate(double worldCoordinate[3], bool current);

    virtual void setupInteraction();

    
    virtual OrthogonalPlane getCurrentViewPlane() const;

    
    virtual void setCurrentViewPlane(const OrthogonalPlane &viewPlane);

    
    void handleNotEnoughMemoryForVisualizationError();

private slots:
    
    
    
    virtual void setInputAndRender(Volume *volume);

private:
    
    void setCurrentWidgetByViewerStatus(ViewerStatus status);

    
    void initializeWorkInProgressByViewerStatus(ViewerStatus status);

    
    void setupRenderWindow();

protected:
    
    Volume *m_mainVolume;

    
    QVTKWidget *m_vtkWidget;

    
    QList<vtkImageData*> m_grabList;

    
    vtkWindowToImageFilter *m_windowToImageFilter;

    
    vtkEventQtSlotConnect *m_vtkQtConnections;

    
    vtkRenderer *m_renderer;

    
    bool m_contextMenuActive;

    
    ToolProxy *m_toolProxy;

    
    bool m_mouseHasMoved;

    
    VoiLutPresetsToolData *m_voiLutData;

    
    bool m_isRenderingEnabled;

    
    PatientBrowserMenu *m_patientBrowserMenu;

    
    QViewerWorkInProgressWidget *m_workInProgressWidget;

    
    double m_defaultFitIntoViewportMarginRate;

private:
    
    OrthogonalPlane m_currentViewPlane;

    
    bool m_isActive;
    
    
    QPoint m_lastAngleDelta;

    
    ViewerStatus m_viewerStatus;
    ViewerStatus m_previousViewerStatus;

    
    QStackedLayout *m_stackedLayout;
};

};  

#endif
