#ifndef DVIEWQMPRVIEWER_H
#define DVIEWQMPRVIEWER_H

#include "ui_qmprextensionbase.h"


class QAction;
class QStringList;
class vtkAxisActor2D;
class vtkImageReslice;
class vtkPlaneSource;
class vtkTransform;

namespace dview {


class DrawerPoint;
class ToolManager;
class Q3DViewer;
class Volume;

 
                                        

                                                                                                                                                      
                                      
   
class QMPRExtension : public QWidget, private ::Ui::QMPRExtensionBase {
Q_OBJECT
public:
    QMPRExtension(QWidget *parent = 0);
    ~QMPRExtension();

    
    void rotateMiddle(double degrees, double rotationAxis[3], vtkPlaneSource *plane);

public slots:
    
    
    
    void setInput(Volume *input);

    
    void switchHorizontalLayout();

    
    void switchToMIPLayout(bool isMIPChecked);

signals:
    
    
    void coronalXAxisChanged(double x1, double x2, double x3);
    void coronalZAxisChanged(double z1, double z2, double z3);
    void sagitalYAxisChanged(double y1, double y2, double y3);

private:
    
    bool isParallel(double axis[3]);

    
    void getSagitalXVector(double x[3]);
    void getSagitalYVector(double y[3]);
    void getCoronalXVector(double x[3]);
    void getCoronalYVector(double y[3]);
    void getAxialXVector(double x[3]);
    void getAxialYVector(double y[3]);

    
    void initializeTools();
    
    
    void initializeZoomTools();
    void initializeROITools();
    void initializeDistanceTools();
    void initializeAngleTools();

    
    
    void updatePlanes();

    
    void updatePlane(vtkPlaneSource *planeSource, vtkImageReslice *reslice, int extentLength[2]);

    
    void initOrientation();

    
    void readSettings();
    void writeSettings();

    
    void updateControls();

    
    void createActors();

    
    void createActions();

    
    void createConnections();

    
    
    void rearrangeToolsMenu(QToolButton *menuButton);
    
    
    void planeIntersection(vtkPlaneSource *plane1, vtkPlaneSource *plane2, double r[3], double t[3]);

    
    void planeIntersection(vtkPlaneSource *plane1, vtkPlaneSource *plane2, vtkPlaneSource *plane3, double intersectionPoint[3]);

    
    void getRotationAxis(vtkPlaneSource *plane, double axis[3]);

    
    void init();

    
    vtkTransform* getWorldToSagitalTransform() const;

private slots:
    
    void rearrangeROIToolsMenu();

    
    void rearrangeAngleToolsMenu();

    
    void rearrangeZoomToolsMenu();

    
    void rearrangeDistanceToolsMenu();
    
    
    void changeSelectedViewer();

    
    void screenShot();

    
    void showScreenshotsExporterDialog();

    
    void handleAxialViewEvents(unsigned long eventID);
    void handleSagitalViewEvents(unsigned long eventID);

    
    bool detectAxialViewAxisActor();
    void detectSagitalViewAxisActor();
    void detectPushSagitalViewAxisActor();

    
    void releaseAxialViewAxisActor();
    void releaseSagitalViewAxisActor();

    void rotateAxialViewAxisActor();
    void rotateSagitalViewAxisActor();

    void pushAxialViewAxisActor();
    void pushSagitalViewAxialAxisActor();
    void pushSagitalViewCoronalAxisActor();

    
    void axialSliceUpdated(int slice);

    
    void updateThickSlab(double value);
    void updateThickSlab(int value);

    
    void showViewerInformation(bool show);

    
    void updateProjectionLabel();

private:
    
    
    static const double PickingDistanceThreshold;

    
    vtkImageReslice *m_sagitalReslice, *m_coronalReslice;

    
    vtkTransform *m_transform;

    
    Volume *m_volume;

    
    
    vtkAxisActor2D *m_sagitalOverAxialAxisActor, *m_axialOverSagitalIntersectionAxis, *m_coronalOverAxialIntersectionAxis,
                   *m_coronalOverSagitalIntersectionAxis, *m_thickSlabOverAxialActor, *m_thickSlabOverSagitalActor;

    
    DrawerPoint *m_axialViewSagitalCenterDrawerPoint;
    DrawerPoint *m_axialViewCoronalCenterDrawerPoint;
    DrawerPoint *m_sagitalViewAxialCenterDrawerPoint;
    DrawerPoint *m_sagitalViewCoronalCenterDrawerPoint;

    
    double m_axialSpacing[3];

    
    double m_axialZeroSliceCoordinate;

    
    vtkPlaneSource *m_sagitalPlaneSource, *m_coronalPlaneSource, *m_axialPlaneSource, *m_thickSlabPlaneSource;

    
    double m_sagitalTranslation[3];

    
    int m_sagitalExtentLength[2];
    
    int m_coronalExtentLength[2];

    
    QStringList m_extensionToolsList;

    
    double m_initialPickX, m_initialPickY;
    vtkPlaneSource *m_pickedActorPlaneSource;
    vtkImageReslice *m_pickedActorReslice;

    
    double m_thickSlab;

    
    QAction *m_horizontalLayoutAction;
    
    QAction *m_mipAction;

    
    Q3DViewer *m_mipViewer;

    
    enum { None, Rotating, Pushing };
    int m_state;

    
    ToolManager *m_toolManager;
};

};  

#endif
