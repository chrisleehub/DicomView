#include "pdfextensionmediator.h"

#include "extensioncontext.h"

namespace dview {

PdfExtensionMediator::PdfExtensionMediator(QObject *parent)
    : ExtensionMediator(parent)
{
}

PdfExtensionMediator::~PdfExtensionMediator()
{
}

bool PdfExtensionMediator::initializeExtension(QWidget *extension, const ExtensionContext &extensionContext)
{
    QPdfExtension *pdfExtension;

    if (!(pdfExtension = qobject_cast<QPdfExtension*>(extension)))
    {
        return false;
    }

    pdfExtension->setPatient(extensionContext.getPatient());

    return true;
}

DisplayableID PdfExtensionMediator::getExtensionID() const
{
    return DisplayableID("PdfExtension", tr("PDF"));
}

DicomEntityFlags PdfExtensionMediator::getSupportedDicomEntities() const
{
    return DicomEntity::EncapsulatedDocument;
}

} 
