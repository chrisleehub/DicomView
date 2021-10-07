#include "mammographyimagehelper.h"

#include "image.h"
#include "study.h"
#include "coresettings.h"
#include "logging.h"

#include <QStringList>

namespace dview {

MammographyImageHelper::MammographyImageHelper()
{
}

MammographyImageHelper::~MammographyImageHelper()
{
}

const PatientOrientation MammographyImageHelper::getImageOrientationPresentation(Image *image)
{
    QString projection = getMammographyProjectionLabel(image);
    QString laterality = image->getImageLaterality();
    
    
    PatientOrientation desiredOrientation;
    if (projection == "CC" || projection == "XCC" || projection == "XCCL" || projection == "XCCM" || projection == "FB")
    {
        if (laterality == PatientOrientation::LeftLabel)
        {
            desiredOrientation.setLabels(PatientOrientation::AnteriorLabel, PatientOrientation::RightLabel);
        }
        else if (laterality == PatientOrientation::RightLabel)
        {
            desiredOrientation.setLabels(PatientOrientation::PosteriorLabel, PatientOrientation::LeftLabel);
        }
    }
    else if (projection == "MLO" || projection == "ML" || projection == "LM" || projection == "LMO" || projection == "SIO")
    {
        if (laterality == PatientOrientation::LeftLabel)
        {
            desiredOrientation.setLabels(PatientOrientation::AnteriorLabel, PatientOrientation::FeetLabel);
        }
        else if (laterality == PatientOrientation::RightLabel)
        {
            desiredOrientation.setLabels(PatientOrientation::PosteriorLabel, PatientOrientation::FeetLabel);
        }
    }
    else
    {
        DEBUG_LOG("Unknown projection found: " + projection);
    }

    return desiredOrientation;
}

const QStringList MammographyImageHelper::getMammographyAutoOrientationExceptions()
{
    Settings settings;
    QStringList mammographyAutoOrientationExceptions = settings.getValue(CoreSettings::MammographyAutoOrientationExceptions).toStringList();

    return mammographyAutoOrientationExceptions;
}

bool MammographyImageHelper::isStandardMammographyImage(Image *image)
{
    if (!image)
    {
        return false;
    }

    Series *imageSeries = image->getParentSeries();
    if (!imageSeries)
    {
        return false;
    }

    if (imageSeries->getModality() != "MG")
    {
        return false;
    }

    Study *imageStudy = imageSeries->getParentStudy();
    if (!imageStudy)
    {
        return true;
    }

    QString studyDescription = imageStudy->getDescription();
    
    bool hasException = false;

    QListIterator<QString> iterator(getMammographyAutoOrientationExceptions());
    while (!hasException && iterator.hasNext())
    {
        hasException = studyDescription.contains(iterator.next(), Qt::CaseInsensitive);
    }

    return !hasException;
}

const QString MammographyImageHelper::getMammographyProjectionLabel(Image *image)
{
    QString projectionLabel;

    if (!image)
    {
        return projectionLabel;
    }

    QString codeMeaning = image->getViewCodeMeaning();
    
    
    
    if (codeMeaning == "medio-lateral")
    {
        projectionLabel = "ML";
    }
    else if (codeMeaning == "medio-lateral oblique")
    {
        projectionLabel = "MLO";
    }
    else if (codeMeaning == "latero-medial")
    {
        projectionLabel = "LM";
    }
    else if (codeMeaning == "latero-medial oblique")
    {
        projectionLabel = "LMO";
    }
    else if (codeMeaning == "cranio-caudal")
    {
        projectionLabel = "CC";
    }
    else if (codeMeaning == "caudo-cranial (from below)")
    {
        projectionLabel = "FB";
    }
    else if (codeMeaning == "superolateral to inferomedial oblique")
    {
        projectionLabel = "SIO";
    }
    else if (codeMeaning == "exaggerated cranio-caudal")
    {
        projectionLabel = "XCC";
    }
    else if (codeMeaning == "cranio-caudal exaggerated laterally")
    {
        projectionLabel = "XCCL";
    }
    else if (codeMeaning == "cranio-caudal exaggerated medially")
    {
        projectionLabel = "XCCM";
    }

    return projectionLabel;
}

}
