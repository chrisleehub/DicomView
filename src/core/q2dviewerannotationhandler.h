#ifndef DVIEWQ2DVIEWERANNOTATIONHANDLER_H
#define DVIEWQ2DVIEWERANNOTATIONHANDLER_H

#include <QString>
#include "annotationflags.h"

class vtkCornerAnnotation;
class vtkTextActor;

namespace dview {

class Q2DViewer;
class Series;

 
                                                   
                                                                                                                                       
                                                                                   
  
class Q2DViewerAnnotationHandler {
public:
    Q2DViewerAnnotationHandler(Q2DViewer *viewer);
    ~Q2DViewerAnnotationHandler();

    
    void enableAnnotations(AnnotationFlags annotations);
    
    void disableAnnotations(AnnotationFlags annotations);

    
    void updateAnnotations(AnnotationFlags annotations = AllAnnotations);

private:
    
    enum CornerAnnotationIndexType { LowerLeftCornerIndex = 0, LowerRightCornerIndex = 1, UpperLeftCornerIndex = 2, UpperRightCornerIndex = 3 };
    enum OrientationLabelIndexType { LeftOrientationLabelIndex = 0, BottomOrientationLabelIndex = 1, RightOrientationLabelIndex = 2, TopOrientationLabelIndex = 3 };

private:
    
    void updateMainInformationAnnotation();
    
    void updateAdditionalInformationAnnotation();
    
    void updateVoiLutAnnotation();
    
    void updateSliceAnnotation();
    
    void updatePatientOrientationAnnotation();

    
    QString getStandardAdditionalInformation() const;
    
    QString getMammographyAdditionalInformation() const;
    
    QString getSeriesDescriptiveLabel(Series *series) const;
    
    QString getVoiLutString() const;
    
    QString getSliceLocationString() const;

    
    CornerAnnotationIndexType getCornerForAnnotationType(AnnotationFlag annotation) const;

    
    void setCornerAnnotation(AnnotationFlag annotation, QString text);

    
    void createAnnotations();
    
    
    void createOrientationAnnotations();
    
    
    void addActors();

private:
    
    Q2DViewer *m_2DViewer;
    
    
    vtkCornerAnnotation *m_cornerAnnotations;

    
    vtkTextActor *m_patientOrientationTextActor[4];

    
    AnnotationFlags m_enabledAnnotations;
};

} 

#endif
