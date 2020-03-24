#include "q2dviewerextensionmediator.h"

#include "extensioncontext.h"
#include "dicomviewerapplication.h"

#include <QMessageBox>

namespace dview {

Q2DViewerExtensionMediator::Q2DViewerExtensionMediator(QObject *parent)
 : ExtensionMediator(parent)
{
}

Q2DViewerExtensionMediator::~Q2DViewerExtensionMediator()
{
}

DisplayableID Q2DViewerExtensionMediator::getExtensionID() const
{
    return DisplayableID("Q2DViewerExtension", tr("2D Viewer"));
}

bool Q2DViewerExtensionMediator::initializeExtension(QWidget *extension, const ExtensionContext &extensionContext)
{
    Q2DViewerExtension *q2dviewerExtension;

    if (!(q2dviewerExtension = qobject_cast<Q2DViewerExtension*>(extension)))
    {
        return false;
    }

    Volume *input = extensionContext.getDefaultVolume();
    
    if (!input)
    {
        QMessageBox::information(0, ApplicationNameString, tr("There is not any viewable or supported Series in the selected Studies"));
    }

    q2dviewerExtension->setPatient(extensionContext.getPatient());
#ifdef DICOMVIEWER_LITE
    
    q2dviewerExtension->setInput(input);
#endif

    return true;
}

void Q2DViewerExtensionMediator::viewNewStudiesFromSamePatient(QWidget *extension, const QString &newStudyUID)
{
    if (Q2DViewerExtension *q2dviewerExtension = qobject_cast<Q2DViewerExtension*>(extension))
    {
        q2dviewerExtension->setCurrentStudy(newStudyUID);
    }
}

} 
