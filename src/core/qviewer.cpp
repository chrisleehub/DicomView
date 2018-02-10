#include "qviewer.h"
#include "volume.h"
#include "series.h"
#include "image.h"
#include "toolproxy.h"
#include "patientbrowsermenu.h"

#include "voilutpresetstooldata.h"
#include "qviewerworkinprogresswidget.h"
#include "voiluthelper.h"
#include "logging.h"
#include "mathtools.h"
#include "dicomviewerapplication.h"
#include "coresettings.h"



#include "../dvinterface/qapplicationmainwindow.h"


#include <QStackedLayout>
#include <QContextMenuEvent>
#include <QMessageBox>
#include <QDir>
#include <QScreen>


#include <QVTKWidget.h>
#include <QVTKInteractor.h>
#include <vtkRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkBMPWriter.h>
#include <vtkPNGWriter.h>
#include <vtkPNMWriter.h>
#include <vtkJPEGWriter.h>
#include <vtkTIFFWriter.h>
#include <vtkWindowToImageFilter.h>
#include <vtkEventQtSlotConnect.h>

#include <vtkCamera.h>

namespace dview {

QViewer::QViewer(QWidget *parent)
 : QWidget(parent), m_mainVolume(0), m_contextMenuActive(true), m_mouseHasMoved(false), m_voiLutData(0),
   m_isRenderingEnabled(true), m_isActive(false)
{
    m_lastAngleDelta = QPoint();
    m_defaultFitIntoViewportMarginRate = 0.0;
    m_vtkWidget = new QVTKWidget(this);
    m_vtkWidget->setFocusPolicy(Qt::WheelFocus);
    m_renderer = vtkRenderer::New();

    m_windowToImageFilter = vtkWindowToImageFilter::New();

    setupRenderWindow();

    this->setCurrentViewPlane(OrthogonalPlane::XYPlane);

    
    setupInteraction();

    m_toolProxy = new ToolProxy(this);
    connect(this, SIGNAL(eventReceived(unsigned long)), m_toolProxy, SLOT(forwardEvent(unsigned long)));

    
    setVoiLutData(new VoiLutPresetsToolData(this));

    m_workInProgressWidget = new QViewerWorkInProgressWidget(this);

    
    m_stackedLayout = new QStackedLayout(this);
    m_stackedLayout->setSpacing(0);
    m_stackedLayout->setMargin(0);
    m_stackedLayout->addWidget(m_vtkWidget);
    m_stackedLayout->addWidget(m_workInProgressWidget);

    
    m_previousViewerStatus = m_viewerStatus = NoVolumeInput;
    this->setCurrentWidgetByViewerStatus(m_viewerStatus);
    this->initializeWorkInProgressByViewerStatus(m_viewerStatus);

    this->setMouseTracking(false);
    m_patientBrowserMenu = new PatientBrowserMenu(0);
    
    this->setContextMenuPolicy(Qt::ContextMenuPolicy::NoContextMenu);
    
    this->setAutomaticallyLoadPatientBrowserMenuSelectedInput(true);
}

QViewer::~QViewer()
{
    
    
    delete m_toolProxy;
    m_patientBrowserMenu->deleteLater();
    m_windowToImageFilter->Delete();
    delete m_vtkWidget;
    m_vtkQtConnections->Delete();
    m_renderer->Delete();
}

vtkRenderWindowInteractor* QViewer::getInteractor() const
{
    return m_vtkWidget->GetInteractor();
}

vtkRenderer* QViewer::getRenderer() const
{
    return m_renderer;
}

Volume* QViewer::getMainInput() const
{
    return m_mainVolume;
}

int QViewer::getNumberOfInputs() const
{
    if (hasInput())
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

bool QViewer::hasInput() const
{
    if (getMainInput())
    {
        return true;
    }
    else
    {
        return false;
    }
}

vtkRenderWindow* QViewer::getRenderWindow() const
{
    return m_vtkWidget->GetRenderWindow();
}

QSize QViewer::getRenderWindowSize() const
{
    return QSize(this->getRenderWindow()->GetSize()[0], this->getRenderWindow()->GetSize()[1]);
}

QPoint QViewer::getEventPosition() const
{
    QPoint point(this->getInteractor()->GetEventPosition()[0], this->getInteractor()->GetEventPosition()[1]);
    point *= this->devicePixelRatioF();
    return point;

}

QPoint QViewer::getLastEventPosition() const
{
    QPoint point(this->getInteractor()->GetLastEventPosition()[0], this->getInteractor()->GetLastEventPosition()[1]);
    point *= this->devicePixelRatioF();
    return point;
}

QPoint QViewer::getWheelAngleDelta() const
{
    return m_lastAngleDelta;
}

bool QViewer::isActive() const
{
    return m_isActive;
}

ToolProxy* QViewer::getToolProxy() const
{
    return m_toolProxy;
}

void QViewer::eventHandler(vtkObject *object, unsigned long vtkEvent, void *clientData, void *callData, vtkCommand *command)
{
    Q_UNUSED(object);
    Q_UNUSED(clientData);
    Q_UNUSED(callData);
    Q_UNUSED(command);

#ifdef Q_OS_OSX
    
    
    switch (vtkEvent)
    {
        case vtkCommand::MouseWheelForwardEvent:
        case vtkCommand::MouseWheelBackwardEvent:
        {
            QWheelEvent *e = (QWheelEvent*)callData; 
            if (e)
            {
                if (e->delta() == 0 || e->orientation() == Qt::Horizontal)
                {
                    return;
                }
            }
        }
    }
#endif

    if (vtkEvent == vtkCommand::MouseWheelForwardEvent || vtkEvent == vtkCommand::MouseWheelBackwardEvent)
    {
        QWheelEvent *event = (QWheelEvent*)callData; 
        if (event)
        {
            m_lastAngleDelta = event->angleDelta();
        }
    }

    
    
    switch (vtkEvent)
    {
        case QVTKInteractor::vtkCustomEvents::ContextMenuEvent:
        case vtkCommand::LeftButtonPressEvent:
        case vtkCommand::RightButtonPressEvent:
        case vtkCommand::MiddleButtonPressEvent:
        case vtkCommand::MouseWheelForwardEvent:
        case vtkCommand::MouseWheelBackwardEvent:
            m_mouseHasMoved = false;
            setActive(true);
            if (vtkEvent == vtkCommand::LeftButtonPressEvent && getInteractor()->GetRepeatCount() == 1)
            {
                emit doubleClicked();

                if (getToolProxy()->isToolActive("ZoomTool"))
                {
                    return; 
                }
            }
            break;

        case vtkCommand::MouseMoveEvent:
            m_mouseHasMoved = true;
            break;

        case vtkCommand::RightButtonReleaseEvent:
            if (!m_mouseHasMoved)
            {
                contextMenuRelease();
            }
            break;
    }
    emit eventReceived(vtkEvent);
}

void QViewer::setActive(bool active)
{
    if (!m_isActive && active)
    {
        m_isActive = true;
        emit selected();
    }
    else
    {
        m_isActive = active;
    }
}

void QViewer::computeDisplayToWorld(double x, double y, double z, double worldPoint[3])
{
    vtkRenderer *renderer = this->getRenderer();
    if (renderer)
    {
        double homogeneousWorldPoint[4];
        renderer->SetDisplayPoint(x, y, z);
        renderer->DisplayToWorld();
        renderer->GetWorldPoint(homogeneousWorldPoint);
        
        double divisor = 1.0;
        if (homogeneousWorldPoint[3])
        {
            divisor = homogeneousWorldPoint[3];
        }
        worldPoint[0] = homogeneousWorldPoint[0] / divisor;
        worldPoint[1] = homogeneousWorldPoint[1] / divisor;
        worldPoint[2] = homogeneousWorldPoint[2] / divisor;
    }
}

void QViewer::computeWorldToDisplay(double x, double y, double z, double displayPoint[3])
{
    vtkRenderer *renderer = this->getRenderer();
    if (renderer)
    {
        renderer->SetWorldPoint(x, y, z, 1.0);
        renderer->WorldToDisplay();
        renderer->GetDisplayPoint(displayPoint);
    }
}

void QViewer::getEventWorldCoordinate(double worldCoordinate[3])
{
    getRecentEventWorldCoordinate(worldCoordinate, true);
}

void QViewer::getLastEventWorldCoordinate(double worldCoordinate[3])
{
    getRecentEventWorldCoordinate(worldCoordinate, false);
}

void QViewer::getRecentEventWorldCoordinate(double worldCoordinate[3], bool current)
{
    QPoint position;

    if (current)
    {
        position = this->getEventPosition();
    }
    else
    {
        position = this->getLastEventPosition();
    }

    this->computeDisplayToWorld(position.x(), position.y(), 0, worldCoordinate);
}

void QViewer::setupInteraction()
{
    Q_ASSERT(m_renderer);

    
    this->getInteractor()->RemoveObservers(vtkCommand::LeftButtonPressEvent);
    this->getInteractor()->RemoveObservers(vtkCommand::RightButtonPressEvent);
    this->getInteractor()->RemoveObservers(vtkCommand::MouseWheelForwardEvent);
    this->getInteractor()->RemoveObservers(vtkCommand::MouseWheelBackwardEvent);
    this->getInteractor()->RemoveObservers(vtkCommand::MiddleButtonPressEvent);
    this->getInteractor()->RemoveObservers(vtkCommand::CharEvent);

    m_vtkQtConnections = vtkEventQtSlotConnect::New();
    
    m_vtkQtConnections->Connect(this->getInteractor(), vtkCommand::AnyEvent, this, SLOT(eventHandler(vtkObject*, unsigned long, void*, void*, vtkCommand*)));
}

vtkCamera* QViewer::getActiveCamera()
{
    return (this->getRenderer() ? this->getRenderer()->GetActiveCamera() : NULL);
}

bool QViewer::saveGrabbedViews(const QString &baseName, FileType extension)
{
    if (!m_grabList.empty())
    {
        vtkImageWriter *writer;
        QString fileExtension;
        switch (extension)
        {
            case PNG:
                writer = vtkPNGWriter::New();
                fileExtension = "png";
                break;

            case JPEG:
                writer = vtkJPEGWriter::New();
                fileExtension = "jpg";
                break;

            case TIFF:
                writer = vtkTIFFWriter::New();
                fileExtension = "tiff";
                break;

            case PNM:
                writer = vtkPNMWriter::New();
                fileExtension = "pnm";
                break;

            case BMP:
                writer = vtkBMPWriter::New();
                fileExtension = "bmp";
                break;

            case DICOM:
                
                DEBUG_LOG("El format DICOM encara no està suportat per guardar imatges");
                return false;

            case META:
                
                DEBUG_LOG("El format META encara no està suportat per guardar imatges");
                return false;
        }
        int count = m_grabList.count();
        if (count == 1)
        {
            
            writer->SetInputData(m_grabList.at(0));
            writer->SetFileName(qPrintable(QString("%1.%2").arg(baseName).arg(fileExtension)));
            writer->Write();
        }
        else if (count > 1)
        {
            
            
            int i = 0;
            int padding = QString::number(count).size();
            foreach (vtkImageData *image, m_grabList)
            {
                writer->SetInputData(image);
                writer->SetFileName(qPrintable(QString("%1-%2.%3").arg(baseName).arg(i, padding, 10, QChar('0')).arg(fileExtension)));
                writer->Write();
                i++;
            }
        }
        writer->Delete();
        
        clearGrabbedViews();
        return true;
    }
    else
    {
        return false;
    }
}

void QViewer::clearGrabbedViews()
{
    foreach (vtkImageData *image, m_grabList)
    {
        image->Delete();
    }
    m_grabList.clear();
}

void QViewer::render()
{
    
    
    
    if (m_isRenderingEnabled && getViewerStatus() == VisualizingVolume)
    {
        try
        {
            this->getRenderWindow()->Render();
        }
        catch (const std::bad_alloc &ba)
        {
            WARN_LOG(QString("bad_alloc when trying to render: ").arg(ba.what()));
            handleNotEnoughMemoryForVisualizationError();
        }
    }
}

void QViewer::absoluteZoom(double factor, QPoint zoomCenter)
{
    double currentFactor = getCurrentZoomFactor();

    zoom(currentFactor / (factor * getRenderWindowSize().height()), zoomCenter);
}

double QViewer::getCurrentZoomFactor()
{
    double zoomFactor;

    if (getActiveCamera()->GetParallelProjection())
    {
        zoomFactor = getActiveCamera()->GetParallelScale();
    }
    else
    {
        zoomFactor = getActiveCamera()->GetViewAngle();
    }

    return zoomFactor;
}

void QViewer::zoom(double factor, QPoint zoomCenter)
{
    double worldCenter1[3];
    computeDisplayToWorld(zoomCenter.x(), zoomCenter.y(), 0, worldCenter1);

    if (adjustCameraScaleFactor(factor))
    {
        double worldCenter2[3];
        computeDisplayToWorld(zoomCenter.x(), zoomCenter.y(), 0, worldCenter2);
        Vector3 difference = Vector3(worldCenter1) - Vector3(worldCenter2);
        Vector3 position(getActiveCamera()->GetPosition());
        Vector3 focalPoint(getActiveCamera()->GetFocalPoint());
        position += difference;
        focalPoint += difference;
        getActiveCamera()->SetPosition(position.x, position.y, position.z);
        getActiveCamera()->SetFocalPoint(focalPoint.x, focalPoint.y, focalPoint.z);

        double zoomFactor = getCurrentZoomFactor();

        emit cameraChanged();
        emit zoomChanged(zoomFactor / getRenderWindowSize().height(), zoomCenter);
        this->render();
    }
}

void QViewer::pan(double motionVector[3])
{
    if (!this->hasInput())
    {
        return;
    }

    vtkCamera *camera = getActiveCamera();
    if (!camera)
    {
        DEBUG_LOG("No hi ha càmera");
        return;
    }

    double viewFocus[4], viewPoint[3];
    camera->GetFocalPoint(viewFocus);
    camera->GetPosition(viewPoint);
    camera->SetFocalPoint(motionVector[0] + viewFocus[0], motionVector[1] + viewFocus[1], motionVector[2] + viewFocus[2]);
    camera->SetPosition(motionVector[0] + viewPoint[0], motionVector[1] + viewPoint[1], motionVector[2] + viewPoint[2]);

    
    if (this->getInteractor()->GetLightFollowCamera())
    {
        vtkRenderer *renderer = getRenderer();
        Q_ASSERT(renderer);
        renderer->UpdateLightsGeometryToFollowCamera();
    }

    double xyz[3];
    getCurrentFocalPoint(xyz);

    emit cameraChanged();
    emit panChanged(xyz);
    this->render();
}

bool QViewer::getCurrentFocalPoint(double focalPoint[3])
{
    vtkCamera *camera = getActiveCamera();
    if (!camera)
    {
        DEBUG_LOG("No hi ha càmera");
        return false;
    }

    camera->GetFocalPoint(focalPoint);

    return true;
}

VoiLut QViewer::getCurrentVoiLut() const
{
    return VoiLut();
}

Vector3 QViewer::getViewPlaneNormal()
{
    Vector3 normal;
    getActiveCamera()->GetViewPlaneNormal(normal.x, normal.y, normal.z);
    return normal;
}

bool QViewer::scaleToFit3D(double topCorner[3], double bottomCorner[3], double marginRate)
{
    if (!hasInput())
    {
        return false;
    }

    
    double displayTopLeft[3], displayBottomRight[3];
    this->computeWorldToDisplay(topCorner[0], topCorner[1], topCorner[2], displayTopLeft);
    this->computeWorldToDisplay(bottomCorner[0], bottomCorner[1], bottomCorner[2], displayBottomRight);

    
    double width, height;
    width = fabs(displayTopLeft[0] - displayBottomRight[0]);
    height = fabs(displayTopLeft[1] - displayBottomRight[1]);

    
    
    QSize size = this->getRenderWindowSize();
    double ratio = qMin(size.width() / width, size.height() / height);
    double factor = ratio * (1.0 - marginRate);
    
    return adjustCameraScaleFactor(factor);
}

void QViewer::fitRenderingIntoViewport()
{
    
    double bounds[6];
    getCurrentRenderedItemBounds(bounds);
    
    double topCorner[3];
    double bottomCorner[3];
    for (int i = 0; i < 3; ++i)
    {
        topCorner[i] = bounds[i * 2];
        bottomCorner[i] = bounds[i * 2 + 1];
    }

    
    if (scaleToFit3D(topCorner, bottomCorner, m_defaultFitIntoViewportMarginRate))
    {
        render();
    }
}

VoiLutPresetsToolData* QViewer::getVoiLutData() const
{
    return m_voiLutData;
}

void QViewer::setVoiLutData(VoiLutPresetsToolData *voiLutData)
{
    if (m_voiLutData)
    {
        disconnect(m_voiLutData, 0, this, 0);
        delete m_voiLutData;
    }

    m_voiLutData = voiLutData;
    connect(m_voiLutData, SIGNAL(currentPresetChanged(VoiLut)), SLOT(setVoiLut(VoiLut)));
    connect(m_voiLutData, SIGNAL(presetSelected(VoiLut)), SLOT(setVoiLut(VoiLut)));
}

void QViewer::grabCurrentView()
{
    m_windowToImageFilter->Update();
    m_windowToImageFilter->Modified();

    vtkImageData *image = vtkImageData::New();
    image->ShallowCopy(m_windowToImageFilter->GetOutput());
    m_grabList << image;
}

void QViewer::resetView(const OrthogonalPlane &view)
{
    setCameraOrientation(view);
}

void QViewer::resetView(const AnatomicalPlane &desiredAnatomicalPlane)
{
    if (!hasInput())
    {
        return;
    }

    
    enableRendering(false);

    
    const OrthogonalPlane &orthogonalPlane = getMainInput()->getCorrespondingOrthogonalPlane(desiredAnatomicalPlane);
    resetView(orthogonalPlane);
    
    
    setDefaultOrientation(desiredAnatomicalPlane);

    
    enableRendering(true);
    fitRenderingIntoViewport();

    emit anatomicalViewChanged(desiredAnatomicalPlane);
}

void QViewer::resetViewToAxial()
{
    resetView(AnatomicalPlane::Axial);
}

void QViewer::resetViewToCoronal()
{
    resetView(AnatomicalPlane::Coronal);
}

void QViewer::resetViewToSagital()
{
    resetView(AnatomicalPlane::Sagittal);
}

void QViewer::resetViewToAcquisitionPlane()
{
    resetView(OrthogonalPlane::XYPlane);
    fitRenderingIntoViewport();
}

void QViewer::enableContextMenu()
{
    m_contextMenuActive = true;
}

void QViewer::disableContextMenu()
{
    m_contextMenuActive = false;
}

void QViewer::contextMenuRelease()
{
    

    
    QPoint point = this->getEventPosition();
    point /= this->devicePixelRatioF(); 

    
    QSize size = this->getRenderWindowSize();
    size /= this->devicePixelRatioF(); 
    point.setY(size.height() - point.y());



    
    QPoint globalPoint = this->mapToGlobal(point);
    QContextMenuEvent contextMenuEvent(QContextMenuEvent::Mouse, point, globalPoint);
    this->contextMenuEvent(&contextMenuEvent);
}

void QViewer::updateVoiLutData()
{
    if (!hasInput())
    {
        return;
    }

    VoiLutHelper().initializeVoiLutData(m_voiLutData, getMainInput());
}

void QViewer::setCameraOrientation(const OrthogonalPlane &orientation)
{
    vtkCamera *camera = getActiveCamera();
    if (camera)
    {
        setCameraViewPlane(orientation);
        this->getRenderer()->ResetCamera();
        this->render();
    }
}

void QViewer::setCameraViewPlane(const OrthogonalPlane &viewPlane)
{
    vtkCamera *camera = getActiveCamera();
    if (!camera)
    {
        return;
    }

    this->setCurrentViewPlane(viewPlane);

    
    camera->SetFocalPoint(0.0, 0.0, 0.0);
    switch (this->getCurrentViewPlane())
    {
        case OrthogonalPlane::XYPlane:
            camera->SetViewUp(0.0, -1.0, 0.0);
            camera->SetPosition(0.0, 0.0, -1.0);
            break;

        case OrthogonalPlane::YZPlane:
            camera->SetViewUp(0.0, 0.0, 1.0);
            camera->SetPosition(1.0, 0.0, 0.0);
            break;

        case OrthogonalPlane::XZPlane:
            camera->SetViewUp(0.0, 0.0, 1.0);
            camera->SetPosition(0.0, -1.0, 0.0);
            break;
    }
}

bool QViewer::adjustCameraScaleFactor(double factor)
{
    if (MathTools::isNaN(factor))
    {
        DEBUG_LOG("Scale factor is NaN. No scale factor will be applied.");
        return false;
    }

    vtkRenderer *renderer = getRenderer();
    if (!renderer)
    {
        DEBUG_LOG("Renderer is NULL. No scale factor will be applied.");
        return false;
    }
    
    getActiveCamera()->Zoom(factor);
    
    if (this->getInteractor()->GetLightFollowCamera())
    {
        renderer->UpdateLightsGeometryToFollowCamera();
    }

    return true;
}

void QViewer::setDefaultOrientation(const AnatomicalPlane &anatomicalPlane)
{
    Q_UNUSED(anatomicalPlane);
}

QString QViewer::getInputIdentifier() const
{
    QString selectedItem;
    if (hasInput())
    {
        selectedItem = QString::number(getMainInput()->getIdentifier().getValue());
    }

    return selectedItem;
}

void QViewer::contextMenuEvent(QContextMenuEvent *menuEvent)
{
    if (m_contextMenuActive)
    {
        
        
        
        
        QApplicationMainWindow *mainWindow = QApplicationMainWindow::getActiveApplicationMainWindow();
        if (!mainWindow)
        {
            return;
        }

        
        m_patientBrowserMenu->setPatient(mainWindow->getCurrentPatient());

        QString selectedItem = getInputIdentifier();
        m_patientBrowserMenu->popup(menuEvent->globalPos(), selectedItem); 
    }
}

void QViewer::enableRendering(bool enable)
{
    m_isRenderingEnabled = enable;
}

PatientBrowserMenu* QViewer::getPatientBrowserMenu() const
{
    return m_patientBrowserMenu;
}

void QViewer::setAutomaticallyLoadPatientBrowserMenuSelectedInput(bool load)
{
    if (load)
    {
        connect(m_patientBrowserMenu, SIGNAL(selectedVolume(Volume*)), this, SLOT(setInputAndRender(Volume*)));
    }
    else
    {
        disconnect(m_patientBrowserMenu, SIGNAL(selectedVolume(Volume*)), this, SLOT(setInputAndRender(Volume*)));
    }
}

QViewer::ViewerStatus QViewer::getViewerStatus() const
{
    return m_viewerStatus;
}

QViewer::ViewerStatus QViewer::getPreviousViewerStatus() const
{
    return m_previousViewerStatus;
}

void QViewer::setViewerStatus(ViewerStatus status)
{
    if (m_viewerStatus != status)
    {
        m_previousViewerStatus = m_viewerStatus;
        m_viewerStatus = status;
        this->setCurrentWidgetByViewerStatus(status);
        this->initializeWorkInProgressByViewerStatus(status);
        emit viewerStatusChanged();
    }
}

void QViewer::setCurrentWidgetByViewerStatus(ViewerStatus status)
{
    if (status == NoVolumeInput || status == VisualizingVolume)
    {
        m_stackedLayout->setCurrentWidget(m_vtkWidget);
    }
    else
    {
        m_stackedLayout->setCurrentWidget(m_workInProgressWidget);
    }
}

void QViewer::initializeWorkInProgressByViewerStatus(ViewerStatus status)
{
    m_workInProgressWidget->reset();
    switch (status)
    {
        case NoVolumeInput:
        case VisualizingVolume:
            
            break;
        
        case DownloadingVolume:
            m_workInProgressWidget->setTitle(tr("Downloading related study..."));
            break;
        
        case LoadingVolume:
            m_workInProgressWidget->setTitle(tr("Loading data..."));
            break;
        
        case DownloadingError:
            m_workInProgressWidget->setTitle(tr("Error downloading related study"));
            m_workInProgressWidget->showError(QString());
            break;
        
        case LoadingError:
            m_workInProgressWidget->setTitle(tr("Error loading data"));
            break;

        case VisualizingError:
            m_workInProgressWidget->setTitle(tr("Error visualizing data"));
            break;
    }
}

void QViewer::setInputAndRender(Volume *volume)
{
    this->setInput(volume);
    this->render();
}

void QViewer::setVoiLut(const VoiLut &voiLut)
{
    Q_UNUSED(voiLut)
}

OrthogonalPlane QViewer::getCurrentViewPlane() const
{
    return m_currentViewPlane;
}

void QViewer::setCurrentViewPlane(const OrthogonalPlane &viewPlane)
{
    m_currentViewPlane = viewPlane;
}

void QViewer::handleNotEnoughMemoryForVisualizationError()
{
    setViewerStatus(VisualizingError);
    m_workInProgressWidget->showError(tr("There's not enough memory for the rendering process. Try to close all the open %1 windows, restart the application "
        "and try again. If the problem persists, adding more RAM memory or switching to a 64-bit operating system may solve the problem.")
        .arg(ApplicationNameString));
    
    
    
    unsetCursor();
    
    setupRenderWindow();
}

void QViewer::setupRenderWindow()
{
    vtkSmartPointer<vtkRenderWindow> renderWindow = vtkSmartPointer<vtkRenderWindow>::New();
    
    
    renderWindow->SetInteractor(getInteractor());
    renderWindow->AddRenderer(getRenderer());
    renderWindow->DoubleBufferOn();
    renderWindow->LineSmoothingOn();
    renderWindow->SetDPI(QGuiApplication::primaryScreen()->logicalDotsPerInch());

    if (!Settings().getValue(CoreSettings::DontForceMultiSampling).toBool())
    {
        
        
        renderWindow->SetMultiSamples(8);
    }

    
    
    
    getRenderWindow()->RemoveRenderer(getRenderer());

    m_vtkWidget->SetRenderWindow(renderWindow);
    m_windowToImageFilter->SetInput(renderWindow);
}

};  
