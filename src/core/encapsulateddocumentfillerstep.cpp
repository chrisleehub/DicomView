#include "encapsulateddocumentfillerstep.h"

#include "dicomtagreader.h"
#include "encapsulateddocument.h"
#include "patientfillerinput.h"
#include "series.h"

namespace dview {

EncapsulatedDocumentFillerStep::EncapsulatedDocumentFillerStep()
{
}

EncapsulatedDocumentFillerStep::~EncapsulatedDocumentFillerStep()
{
}

bool EncapsulatedDocumentFillerStep::fillIndividually()
{
    const DICOMTagReader *dicomReader = m_input->getDICOMFile();

    if (!dicomReader)
    {
        return false;
    }

    
    if (dicomReader->getValueAttributeAsQString(DICOMSOPClassUID) == UIDEncapsulatedPDFStorage)
    {
        EncapsulatedDocument *document = new EncapsulatedDocument();
        document->setTransferSyntaxUid(dicomReader->getValueAttributeAsQString(DICOMTransferSyntaxUID));
        document->setSopInstanceUid(dicomReader->getValueAttributeAsQString(DICOMSOPInstanceUID));
        document->setInstanceNumber(dicomReader->getValueAttributeAsQString(DICOMInstanceNumber));
        document->setDocumentTitle(dicomReader->getValueAttributeAsQString(DICOMDocumentTitle));
        document->setMimeTypeOfEncapsulatedDocument(dicomReader->getValueAttributeAsQString(DICOMMIMETypeOfEncapsulatedDocument));
        document->setPath(dicomReader->getFileName());
        document->setDicomSource(m_input->getDICOMSource());

        m_input->getCurrentSeries()->addEncapsulatedDocument(document);
    }

    return true;
}

} 
