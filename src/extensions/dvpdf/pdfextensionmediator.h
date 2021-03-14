#ifndef DVIEW_PDFEXTENSIONMEDIATOR_H
#define DVIEW_PDFEXTENSIONMEDIATOR_H

#include "extensionmediator.h"

#include "installextension.h"
#include "qpdfextension.h"

namespace dview {

 
                                                                               
  
class PdfExtensionMediator : public ExtensionMediator {

    Q_OBJECT

public:

    explicit PdfExtensionMediator(QObject *parent = nullptr);
    ~PdfExtensionMediator() override;

    bool initializeExtension(QWidget *extension, const ExtensionContext &extensionContext) override;
    DisplayableID getExtensionID() const override;
    DicomEntityFlags getSupportedDicomEntities() const override;

};

static InstallExtension<QPdfExtension, PdfExtensionMediator> registerPdfExtension;

} 

#endif 
