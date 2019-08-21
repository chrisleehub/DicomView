#include "patientorientation.h"

#include <QRegExp>
#include <QStringList>
#include <cmath>

#include "dicomvaluerepresentationconverter.h"
#include "imageorientation.h"
#include "logging.h"

namespace dview {

const QString PatientOrientation::LeftLabel("L");
const QString PatientOrientation::RightLabel("R");
const QString PatientOrientation::PosteriorLabel("P");
const QString PatientOrientation::AnteriorLabel("A");
const QString PatientOrientation::HeadLabel("H");
const QString PatientOrientation::FeetLabel("F");

bool PatientOrientation::setLabels(const QString &rowDirectionLabel, const QString &columnDirectionLabel, const QString &normalDirectionLabel)
{
    QString dicomFormattedString = rowDirectionLabel + DICOMValueRepresentationConverter::ValuesSeparator + columnDirectionLabel;

    if (!normalDirectionLabel.isEmpty())
    {
        dicomFormattedString += DICOMValueRepresentationConverter::ValuesSeparator + normalDirectionLabel;
    }
    
    return setDICOMFormattedPatientOrientation(dicomFormattedString);
}

bool PatientOrientation::setDICOMFormattedPatientOrientation(const QString &patientOrientation)
{
    if (validateDICOMFormattedPatientOrientationString(patientOrientation))
    {
        m_patientOrientationString = patientOrientation;
        return true;
    }
    else
    {
        m_patientOrientationString = "";
        return false;
    }
}

QString PatientOrientation::getDICOMFormattedPatientOrientation() const
{
    return m_patientOrientationString;
}

void PatientOrientation::setPatientOrientationFromImageOrientation(const ImageOrientation &imageOrientation)
{
    QString rowLabel = this->getOrientationLabelFromDirectionVector(imageOrientation.getRowVector());
    QString columnLabel = this->getOrientationLabelFromDirectionVector(imageOrientation.getColumnVector());
    QString normalLabel = this->getOrientationLabelFromDirectionVector(imageOrientation.getNormalVector());

    if (!setLabels(rowLabel, columnLabel, normalLabel))
    {
        DEBUG_LOG("makePatientOrientationFromImageOrientationPatient() ha generat una cadena d'orientació de pacient invàlida");
    }
}

QString PatientOrientation::getRowDirectionLabel() const
{
    return getNthDirectionLabel(0);
}

QString PatientOrientation::getColumnDirectionLabel() const
{
    return getNthDirectionLabel(1);
}

QString PatientOrientation::getNormalDirectionLabel() const
{
    return getNthDirectionLabel(2);
}

QString PatientOrientation::getNthDirectionLabel(int i) const
{
    QString label;
    
    if (!m_patientOrientationString.isEmpty())
    {
        QStringList labelList = m_patientOrientationString.split(DICOMValueRepresentationConverter::ValuesSeparator);
        if (labelList.size() >= i + 1 && i >= 0)
        {
            label = labelList.at(i);
        }
    }

    return label;
}

QString PatientOrientation::getOppositeOrientationLabel(const QString &label)
{
    int i = 0;
    QString oppositeLabel;
    while (i < label.size())
    {
        if (QString(label.at(i)) == PatientOrientation::LeftLabel)
        {
            oppositeLabel += PatientOrientation::RightLabel;
        }
        else if (QString(label.at(i)) == PatientOrientation::RightLabel)
        {
            oppositeLabel += PatientOrientation::LeftLabel;
        }
        else if (QString(label.at(i)) == PatientOrientation::AnteriorLabel)
        {
            oppositeLabel += PatientOrientation::PosteriorLabel;
        }
        else if (QString(label.at(i)) == PatientOrientation::PosteriorLabel)
        {
            oppositeLabel += PatientOrientation::AnteriorLabel;
        }
        else if (QString(label.at(i)) == PatientOrientation::HeadLabel)
        {
            oppositeLabel += PatientOrientation::FeetLabel;
        }
        else if (QString(label.at(i)) == PatientOrientation::FeetLabel)
        {
            oppositeLabel += PatientOrientation::HeadLabel;
        }
        else
        {
            oppositeLabel += "?";
        }
        i++;
    }
    return oppositeLabel;
}

bool PatientOrientation::operator==(const PatientOrientation &orientation) const
{
    return m_patientOrientationString == orientation.m_patientOrientationString;
}

bool PatientOrientation::validateDICOMFormattedPatientOrientationString(const QString &string)
{
    
    
    
    QString validOrientationLabels = RightLabel + LeftLabel + AnteriorLabel + PosteriorLabel + HeadLabel + FeetLabel;
    
    
    QString validLabelsExpression = "[" + validOrientationLabels + "]+";
    
    
    
    
    
    
    
    
    QString separatorExpression = DICOMValueRepresentationConverter::ValuesSeparator + DICOMValueRepresentationConverter::ValuesSeparator;
    
    
    
    QString regExpString = "(" + validLabelsExpression + separatorExpression + validLabelsExpression +
        "(" + separatorExpression + validLabelsExpression + ")?)*";

    QRegExp validStringExpression(regExpString);
    return validStringExpression.exactMatch(string);
}

QString PatientOrientation::getOrientationLabelFromDirectionVector(const QVector3D &vector)
{
    QString orientation;

    QString orientationX = vector.x() < 0 ? RightLabel : LeftLabel;
    QString orientationY = vector.y() < 0 ? AnteriorLabel : PosteriorLabel;
    QString orientationZ = vector.z() < 0 ? FeetLabel : HeadLabel;

    double absX = fabs(vector.x());
    double absY = fabs(vector.y());
    double absZ = fabs(vector.z());

    for (int i = 0; i < 3; ++i)
    {
        if (absX > .0001 && absX > absY && absX > absZ)
        {
            orientation += orientationX;
            absX = 0;
        }
        else if (absY > .0001 && absY > absX && absY > absZ)
        {
            orientation += orientationY;
            absY = 0;
        }
        else if (absZ > .0001 && absZ > absX && absZ > absY)
        {
            orientation += orientationZ;
            absZ = 0;
        }
        else
        {
            break;
        }
    }
    
    return orientation;
}

} 
