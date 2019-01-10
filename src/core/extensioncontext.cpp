#include "extensioncontext.h"

#include "patient.h"
#include "volume.h"
#include "logging.h"

namespace dview {

ExtensionContext::ExtensionContext()
{
}

ExtensionContext::~ExtensionContext()
{
}

Patient* ExtensionContext::getPatient() const
{
    return m_patient;
}

void ExtensionContext::setPatient(Patient *patient)
{
    m_patient = patient;
}

Volume *ExtensionContext::getDefaultVolume() const
{
    Volume *defaultVolume = NULL;
    Series *defaultSeries = NULL;
    bool searchForDefaultSeries = false;
    QList<Series*> selectedSeries = m_patient->getSelectedSeries();

    if (selectedSeries.isEmpty())
    {
        searchForDefaultSeries = true;
    }
    else
    {
        
        defaultSeries = selectedSeries.at(0);
        
        if (!defaultSeries->isViewable())
        {
            searchForDefaultSeries = true;
        }
        else
        {
            defaultVolume = defaultSeries->getFirstVolume();
        }
    }
    
    
    if (searchForDefaultSeries)
    {
        bool ok = false;
        foreach (Study *study, m_patient->getStudies())
        {
            QList<Series*> viewableSeries = study->getViewableSeries();
            if (!viewableSeries.isEmpty())
            {
                ok = true;
                defaultVolume = viewableSeries.at(0)->getFirstVolume();
                break;
            }
        }
        if (!ok)
        {
            ERROR_LOG("No hi ha cap serie de l'actual pacient que sigui visualitzable. Retornem volum NUL.");
        }
    }

    return defaultVolume;
}

DicomEntityFlags ExtensionContext::getDicomEntities(QList<Study*> studies) const
{
    if (studies.isEmpty())
    {
        if (m_patient)
        {
            studies = m_patient->getStudies();
        }
    }

    DicomEntityFlags entities;

    foreach (Study *study, studies)
    {
        foreach (Series *series, study->getSeries())
        {
            if (series->hasImages())
            {
                entities.setFlag(DicomEntity::Image);
            }
            if (series->hasEncapsulatedDocuments())
            {
                entities.setFlag(DicomEntity::EncapsulatedDocument);
            }
        }
    }

    return entities;
}

}
