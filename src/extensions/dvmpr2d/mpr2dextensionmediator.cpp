#include "mpr2dextensionmediator.h"

#include "extensioncontext.h"


#include <QMessageBox>

namespace dview {

MPR2DExtensionMediator::MPR2DExtensionMediator(QObject *parent)
 : ExtensionMediator(parent)
{
}

MPR2DExtensionMediator::~MPR2DExtensionMediator()
{
}

DisplayableID MPR2DExtensionMediator::getExtensionID() const
{
    return DisplayableID("MPRExtension", tr("MPR 2D"));
}

bool MPR2DExtensionMediator::initializeExtension(QWidget *extension, const ExtensionContext &extensionContext)
{
    QMPRExtension *mprExtension;

    if (!(mprExtension = qobject_cast<QMPRExtension*>(extension)))
    {
        return false;
    }

    Volume *input = extensionContext.getDefaultVolume();
    if (!input)
    {
        QMessageBox::information(0, tr("DicomViewer"), tr("The selected item is not an image"));
    }
    else
    {
        mprExtension->setInput(input);
    }

    return true;
}

} 
