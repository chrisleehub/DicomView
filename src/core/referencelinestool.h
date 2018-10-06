#ifndef DVIEWREFERENCELINESTOOL_H
#define DVIEWREFERENCELINESTOOL_H

#include "tool.h"

#include "imageplane.h"


class vtkMatrix4x4;

namespace dview {

class ReferenceLinesToolData;
class Q2DViewer;
class DrawerPolygon;
class DrawerLine;

 
                                    
   
class ReferenceLinesTool : public Tool {
Q_OBJECT
public:
    enum { SingleImage, AllImages };

    explicit ReferenceLinesTool(QViewer *viewer, QObject *parent = nullptr);
    ~ReferenceLinesTool() override;

    
    
    void setToolData(ToolData *data) override;

private slots:
    
    void updateProjectionLines();

    
    void updateFrameOfReference();

    
    void updateReferenceImagePlanesToProject();

    
    void updateDataForCurrentInput();
    
    
    
    void setAsReferenceViewer();

private:
    
    void initialize();
    
    
    
    void createPrimitives();

    
    
    void projectIntersection(ImagePlane *referencePlane, ImagePlane *localizerPlane, int drawerLineOffset = 0);
    
    
    
    
    bool computeIntersectionAndUpdateProjectionLines(ImagePlane *localizerPlane, ImagePlane *referencePlane,
                                                     const QList<ImagePlane::CornersLocation> &cornerLocations, int lineOffset);
    
    
    void updateProjectionLinesFromIntersections(double firstIntersectionPoint[3], double secondIntersectionPoint[3], int lineOffset);
    
    
    void updateProjectedLine(int lineOffset, double firstPoint[3], double secondPoint[3]);

    
    void resetProjectedLine(int lineOffset);
    
    
    
    void projectPlane(ImagePlane *planeToProject);

    
    DrawerLine* createNewLine(bool isBackgroundLine = false);

    
    
    void checkAvailableLines();

    
    
    void createAndRemoveLines(int neededLines, QList<DrawerLine*> &linesList, bool areBackgroundLines);

    
    
    bool meetAngleConstraint(ImagePlane *firstPlane, ImagePlane *secondPlane);

private:
    
    static const QString ReferenceLinesDrawerGroup;

    
    static const double MinimumAngleConstraint;
    static const double MaximumAngleConstraint;
    
    
    ReferenceLinesToolData *m_myData;

    
    Q2DViewer *m_2DViewer;

    
    QString m_myFrameOfReferenceUID;

    
    
    DrawerPolygon *m_projectedReferencePlane;

    
    QList<DrawerLine*> m_projectedIntersectionLines;
    QList<DrawerLine*> m_backgroundProjectedIntersectionLines;

    
    
    
    bool m_showPlaneThickness;

    
    
    int m_planesToProject;
};

}

#endif
