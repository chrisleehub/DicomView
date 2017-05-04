#include "q3dorientationmarker.h"

#include "patientorientation.h"


#include <vtkAnnotatedCubeActor.h>
#include <vtkProperty.h>
#include <vtkAxesActor.h>
#include <vtkTextProperty.h>
#include <vtkPropAssembly.h>
#include <vtkAssembly.h>
#include <vtkOrientationMarkerWidget.h>
#include <vtkCaptionActor2D.h>
#include <vtkTransform.h>

namespace dview {

Q3DOrientationMarker::Q3DOrientationMarker(vtkRenderWindowInteractor *interactor, QObject *parent)
 : QObject(parent)
{





    
    
    
    m_cubeActor = vtkAnnotatedCubeActor::New();
    this->setOrientationText(PatientOrientation::LeftLabel, PatientOrientation::RightLabel, PatientOrientation::PosteriorLabel, PatientOrientation::AnteriorLabel, PatientOrientation::HeadLabel,
        PatientOrientation::FeetLabel);






    m_cubeActor->SetXFaceTextRotation(90);
    m_cubeActor->SetYFaceTextRotation(180);
    m_cubeActor->SetZFaceTextRotation(-90);
    m_cubeActor->SetFaceTextScale(0.65);

    vtkProperty *property = m_cubeActor->GetCubeProperty();
    property->SetColor(0.5, 1, 1);
    property = m_cubeActor->GetTextEdgesProperty();
    property->SetLineWidth(1);
    property->SetDiffuse(0);
    property->SetAmbient(1);
    property->SetColor(0.18, 0.28, 0.23);
    m_cubeActor->SetTextEdgesVisibility(true);
    m_cubeActor->SetCubeVisibility(true);
    m_cubeActor->SetFaceTextVisibility(true);

    property = m_cubeActor->GetXPlusFaceProperty();
    property->SetColor(0, 0, 1);
    property->SetInterpolationToFlat();

    property = m_cubeActor->GetXMinusFaceProperty();
    property->SetColor(0, 0, 1);
    property->SetInterpolationToFlat();

    property = m_cubeActor->GetYPlusFaceProperty();
    property->SetColor(0, 1, 0);
    property->SetInterpolationToFlat();

    property = m_cubeActor->GetYMinusFaceProperty();
    property->SetColor(0, 1, 0);
    property->SetInterpolationToFlat();

    property = m_cubeActor->GetZPlusFaceProperty();
    property->SetColor(1, 0, 0);
    property->SetInterpolationToFlat();

    property = m_cubeActor->GetZMinusFaceProperty();
    property->SetColor(1, 0, 0);
    property->SetInterpolationToFlat();

    vtkAxesActor *axes = vtkAxesActor::New();
    axes->SetShaftTypeToCylinder();
    
    axes->SetXAxisLabelText("L");
    axes->SetYAxisLabelText("P");
    axes->SetZAxisLabelText("H");
    axes->SetTotalLength(1.5, 1.5, 1.5);

    vtkTextProperty *textProp = vtkTextProperty::New();
    textProp->ItalicOn();
    textProp->ShadowOn();
    textProp->SetFontFamilyToArial();
    axes->GetXAxisCaptionActor2D()->SetCaptionTextProperty(textProp);

    vtkTextProperty *textProp2 = vtkTextProperty::New();
    textProp2->ShallowCopy(textProp);
    axes->GetYAxisCaptionActor2D()->SetCaptionTextProperty(textProp2);

    vtkTextProperty *textProp3 = vtkTextProperty::New();
    textProp3->ShallowCopy(textProp);
    axes->GetZAxisCaptionActor2D()->SetCaptionTextProperty(textProp3);



    vtkPropAssembly *assembly = vtkPropAssembly::New();

    assembly->AddPart (m_cubeActor);
    assembly->AddPart (axes);










    m_markerWidget = vtkOrientationMarkerWidget::New();
    m_markerWidget->SetInteractor(interactor);
    m_markerWidget->SetOutlineColor(0.93, 0.57, 0.13);
    m_markerWidget->SetOrientationMarker(assembly);
    m_markerWidget->SetViewport(0.0, 0.0, 0.15, 0.3);
    this->setEnabled(true);
    m_markerWidget->InteractiveOn();

    axes->Delete();
    textProp->Delete();
    textProp2->Delete();
    textProp3->Delete();
    assembly->Delete();
}

Q3DOrientationMarker::~Q3DOrientationMarker()
{
    m_cubeActor->Delete();
    m_markerWidget->Delete();
}

void Q3DOrientationMarker::setOrientationText(QString right, QString left, QString posterior, QString anterior, QString superior, QString inferior)
{
    m_cubeActor->SetXPlusFaceText(qPrintable(right));
    m_cubeActor->SetXMinusFaceText(qPrintable(left));
    m_cubeActor->SetYPlusFaceText(qPrintable(posterior));
    m_cubeActor->SetYMinusFaceText(qPrintable(anterior));
    m_cubeActor->SetZPlusFaceText(qPrintable(superior));
    m_cubeActor->SetZMinusFaceText(qPrintable(inferior));
}

void Q3DOrientationMarker::setEnabled(bool enable)
{
    m_markerWidget->SetEnabled(enable);
}

void Q3DOrientationMarker::enable()
{
    this->setEnabled(true);
}

void Q3DOrientationMarker::disable()
{
    this->setEnabled(false);
}

} 
