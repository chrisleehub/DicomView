#include "anatomicalplane.h"

#include "patientorientation.h"

#include <QObject>

namespace dview {

AnatomicalPlane::AnatomicalPlane(Plane plane)
    : m_plane(plane)
{
}

QString AnatomicalPlane::getLabel() const
{
    switch (m_plane)
    {
        case Axial:
            return QObject::tr("AXIAL");

        case Sagittal:
            return QObject::tr("SAGITTAL");

        case Coronal:
            return QObject::tr("CORONAL");

        case Oblique:
            return QObject::tr("OBLIQUE");

        case NotAvailable:
            return QObject::tr("N/A");

        default:
            return QString();
    }
}

QString AnatomicalPlane::getLabelFromPatientOrientation(const PatientOrientation &orientation)
{
    return getPlaneFromPatientOrientation(orientation).getLabel();
}

AnatomicalPlane AnatomicalPlane::getPlaneFromPatientOrientation(const PatientOrientation &orientation)
{
    QString rowAxis = orientation.getRowDirectionLabel();
    QString columnAxis = orientation.getColumnDirectionLabel();

    if (!rowAxis.isEmpty() && !columnAxis.isEmpty())
    {
        if ((rowAxis.startsWith(PatientOrientation::RightLabel) || rowAxis.startsWith(PatientOrientation::LeftLabel)) &&
            (columnAxis.startsWith(PatientOrientation::AnteriorLabel) || columnAxis.startsWith(PatientOrientation::PosteriorLabel)))
        {
            return Axial;
        }
        else if ((columnAxis.startsWith(PatientOrientation::RightLabel) || columnAxis.startsWith(PatientOrientation::LeftLabel)) &&
            (rowAxis.startsWith(PatientOrientation::AnteriorLabel) || rowAxis.startsWith(PatientOrientation::PosteriorLabel)))
        {
            return Axial;
        }
        else if ((rowAxis.startsWith(PatientOrientation::RightLabel) || rowAxis.startsWith(PatientOrientation::LeftLabel)) &&
            (columnAxis.startsWith(PatientOrientation::HeadLabel) || columnAxis.startsWith(PatientOrientation::FeetLabel)))
        {
            return Coronal;
        }
        else if ((columnAxis.startsWith(PatientOrientation::RightLabel) || columnAxis.startsWith(PatientOrientation::LeftLabel)) &&
            (rowAxis.startsWith(PatientOrientation::HeadLabel) || rowAxis.startsWith(PatientOrientation::FeetLabel)))
        {
            return Coronal;
        }
        else if ((rowAxis.startsWith(PatientOrientation::AnteriorLabel) || rowAxis.startsWith(PatientOrientation::PosteriorLabel)) &&
            (columnAxis.startsWith(PatientOrientation::HeadLabel) || columnAxis.startsWith(PatientOrientation::FeetLabel)))
        {
            return Sagittal;
        }
        else if ((columnAxis.startsWith(PatientOrientation::AnteriorLabel) || columnAxis.startsWith(PatientOrientation::PosteriorLabel)) &&
            (rowAxis.startsWith(PatientOrientation::HeadLabel) || rowAxis.startsWith(PatientOrientation::FeetLabel)))
        {
            return Sagittal;
        }
        else
        {
            return Oblique;
        }
    }
    else
    {
        return NotAvailable;
    }
}

PatientOrientation AnatomicalPlane::getDefaultRadiologicalOrienation() const
{
    PatientOrientation orientation;

    switch (m_plane)
    {
        case Axial:
            orientation.setLabels(PatientOrientation::LeftLabel, PatientOrientation::PosteriorLabel);
            break;

        case Sagittal:
            orientation.setLabels(PatientOrientation::PosteriorLabel, PatientOrientation::FeetLabel);
            break;

        case Coronal:
            orientation.setLabels(PatientOrientation::LeftLabel, PatientOrientation::FeetLabel);
            break;

        case Oblique:
        case NotAvailable:
        default:
            
            break;
    }

    return orientation;
}

AnatomicalPlane::operator Plane() const
{
    return m_plane;
}

} 
