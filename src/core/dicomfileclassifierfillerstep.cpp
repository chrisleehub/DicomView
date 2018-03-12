#include "dicomfileclassifierfillerstep.h"

#include "createinformationmodelobject.h"
#include "dicomtagreader.h"
#include "patient.h"
#include "patientfillerinput.h"

namespace dview {

DICOMFileClassifierFillerStep::DICOMFileClassifierFillerStep()
{
}

DICOMFileClassifierFillerStep::~DICOMFileClassifierFillerStep()
{
}

bool DICOMFileClassifierFillerStep::fillIndividually()
{
    Q_ASSERT(m_input);

    const DICOMTagReader *dicomReader = m_input->getDICOMFile();

    Q_ASSERT(dicomReader);

    
    if (!dicomReader->canReadFile())
    {
        return false;
    }

    QString patientID = dicomReader->getValueAttributeAsQString(DICOMPatientID);
    QString studyUID = dicomReader->getValueAttributeAsQString(DICOMStudyInstanceUID);
    QString seriesUID = dicomReader->getValueAttributeAsQString(DICOMSeriesInstanceUID);

    Patient *patient = m_input->getPatientByID(patientID);

    if (!patient)
    {
        patient = CreateInformationModelObject::createPatient(dicomReader);
        m_input->addPatient(patient);
    }

    Study *study = patient->getStudy(studyUID);

    if (!study)
    {
        study = CreateInformationModelObject::createStudy(dicomReader);
        patient->addStudy(study);
    }

    Series *series = study->getSeries(seriesUID);

    if (!series)
    {
        series = CreateInformationModelObject::createSeries(dicomReader);
        study->addSeries(series);
    }

    m_input->setCurrentSeries(series);

    return true;
}

}
