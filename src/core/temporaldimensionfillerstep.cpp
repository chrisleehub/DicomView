#include "temporaldimensionfillerstep.h"
#include "logging.h"
#include "patientfillerinput.h"
#include "patient.h"
#include "study.h"
#include "series.h"
#include "image.h"
#include <QStringList>

namespace dview {

TemporalDimensionFillerStep::TemporalDimensionFillerStep()
: PatientFillerStep()
{
}

TemporalDimensionFillerStep::~TemporalDimensionFillerStep()
{
    VolumeInfo *volumeInfo;
    QHash<int, VolumeInfo*> *volumeHash;

    foreach (Series *key, TemporalDimensionInternalInfo.keys())
    {
        volumeHash = TemporalDimensionInternalInfo.take(key);

        foreach (int volumeNumber, volumeHash->keys())
        {
            volumeInfo = volumeHash->take(volumeNumber);
            delete volumeInfo;
        }

        delete volumeHash;
    }
}

bool TemporalDimensionFillerStep::fillIndividually()
{
    VolumeInfo *volumeInfo;
    bool volumeInfoInitialized = false;

    QString acquisitionNumber;
    if (!m_input->getCurrentImages().isEmpty())
    {
        acquisitionNumber = m_input->getCurrentImages().first()->getAcquisitionNumber();
    }

    
    if (TemporalDimensionInternalInfo.contains(m_input->getCurrentSeries()))
    {
        QHash<int, VolumeInfo*> *volumeHash = TemporalDimensionInternalInfo.value(m_input->getCurrentSeries());

        if (volumeHash->contains(m_input->getCurrentVolumeNumber()))
        {
            
            volumeInfoInitialized = true;
            volumeInfo = volumeHash->value(m_input->getCurrentVolumeNumber());

            if (!volumeInfo->multipleAcquisitionNumber)
            {
                if (volumeInfo->firstAcquisitionNumber != acquisitionNumber)
                {
                    volumeInfo->multipleAcquisitionNumber = true;
                }
            }
        }
        else
        {
            
            volumeInfo = new VolumeInfo;
            volumeHash->insert(m_input->getCurrentVolumeNumber(), volumeInfo);
        }
    }
    else
    {
        QHash<int, VolumeInfo*> *volumeHash = new QHash<int, VolumeInfo*>();
        volumeInfo = new VolumeInfo;
        volumeHash->insert(m_input->getCurrentVolumeNumber(), volumeInfo);
        TemporalDimensionInternalInfo.insert(m_input->getCurrentSeries(), volumeHash);
    }

    
    if (!volumeInfoInitialized)
    {
        volumeInfo->numberOfPhases = 1;
        volumeInfo->numberOfImages = 0;
        volumeInfo->isCTLocalizer = false;
        volumeInfo->firstImagePosition = "";
        volumeInfo->firstAcquisitionNumber = acquisitionNumber;
        volumeInfo->multipleAcquisitionNumber = false;

        
        if (m_input->getCurrentSeries()->isCTLocalizer())
        {
            DEBUG_LOG("La serie amb uid " + m_input->getCurrentSeries()->getInstanceUID() + " no és dinàmica (És un CT LOCALIZER)");
            volumeInfo->isCTLocalizer = true;
        }
    }

    
    if (volumeInfo->isCTLocalizer)
    {
        volumeInfo->numberOfImages += m_input->getCurrentImages().count();
    }
    else
    {
        foreach (Image *image, m_input->getCurrentImages())
        {
            const double *imagePositionPatient = image->getImagePositionPatient();

            if (!(imagePositionPatient[0] == 0. && imagePositionPatient[1] == 0. && imagePositionPatient[2] == 0.))
            {
                QString imagePositionPatientString = QString("%1\\%2\\%3").arg(imagePositionPatient[0])
                                                                          .arg(imagePositionPatient[1])
                                                                          .arg(imagePositionPatient[2]);

                if (volumeInfo->firstImagePosition.isEmpty())
                {
                    volumeInfo->firstImagePosition = imagePositionPatientString;
                }
                else
                {
                    if (volumeInfo->firstImagePosition == imagePositionPatientString)
                    {
                        volumeInfo->numberOfPhases++;
                    }
                }

                if (volumeInfo->phasesPerPositionHash.contains(imagePositionPatientString))
                {
                    
                    volumeInfo->phasesPerPositionHash.insert(imagePositionPatientString, volumeInfo->phasesPerPositionHash.value(imagePositionPatientString) + 1);
                }
                else
                {
                    
                    volumeInfo->phasesPerPositionHash.insert(imagePositionPatientString, 1);
                }
            }

            volumeInfo->numberOfImages++;
        }
    }

    return true;
}

void TemporalDimensionFillerStep::postProcessing()
{
    int currentVolume = -1;
    int currentPhase;
    int numberOfPhases;

    foreach (Series *key, TemporalDimensionInternalInfo.keys())
    {
        QHash<int, VolumeInfo*> *volumeHash = TemporalDimensionInternalInfo.take(key);

        foreach (Image *image, key->getImages())
        {
            if (currentVolume != image->getVolumeNumberInSeries())
            {
                currentVolume = image->getVolumeNumberInSeries();
                if (volumeHash->contains(currentVolume))
                {
                    VolumeInfo *volumeInfo = volumeHash->take(currentVolume);

                    if (volumeInfo->multipleAcquisitionNumber)
                    {
                        numberOfPhases = 1;
                        DEBUG_LOG(QString("No totes les imatges tenen el mateix AcquisitionNumber. Considerem que el volume %1 de la sèrie %2 no és dinàmic.")
                                     .arg(currentVolume).arg(key->getInstanceUID()));
                        INFO_LOG(QString("No totes les imatges tenen el mateix AcquisitionNumber. Considerem que el volume %1 de la sèrie %2 no és dinàmic.")
                                    .arg(currentVolume).arg(key->getInstanceUID()));
                    }
                    else
                    {
                        
                        numberOfPhases = volumeInfo->numberOfPhases;
                        
                        
                        QList<int> phasesList = volumeInfo->phasesPerPositionHash.values();
                        int listSize = phasesList.count();
                        if (listSize > 1 && phasesList.toSet().count() > 1)
                        {
                            numberOfPhases = 1;
                        }
                        
                    }
                    
                    if (volumeInfo)
                    {
                        delete volumeInfo;
                    }
                }
                else
                {
                    numberOfPhases = 1;

                    ERROR_LOG(QString("El volume %1 de la sèrie %2 no ha estat processat! Considerem que no és dinàmic")
                                 .arg(currentVolume).arg(key->getInstanceUID()));
                    DEBUG_LOG(QString("El volume %1 de la sèrie %2 no ha estat processat! Considerem que no és dinàmic")
                                 .arg(currentVolume).arg(key->getInstanceUID()));
                }

                currentPhase = 0;

                if (numberOfPhases > 1)
                {
                    DEBUG_LOG(QString("El volume %1 de la serie %2 és dinamic").arg(currentVolume).arg(key->getInstanceUID()));
                }

            }

            image->setPhaseNumber(currentPhase);

            currentPhase++;
            if (currentPhase == numberOfPhases)
            {
                currentPhase = 0;
            }
        }

        currentVolume = -1;

        delete volumeHash;
    }
}

}
