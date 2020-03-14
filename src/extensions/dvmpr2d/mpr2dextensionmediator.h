#ifndef MPR2DExtensionMediator_H
#define MPR2DExtensionMediator_H

#include "extensionmediator.h"

#include "installextension.h"
#include "qmprextension.h"

namespace dview {

class MPR2DExtensionMediator : public ExtensionMediator {
Q_OBJECT
public:
    MPR2DExtensionMediator(QObject *parent = 0);

    ~MPR2DExtensionMediator();

    virtual bool initializeExtension(QWidget *extension, const ExtensionContext &extensionContext);

    virtual DisplayableID getExtensionID() const;
};

static InstallExtension<QMPRExtension, MPR2DExtensionMediator> registerMPRExtension;

} 

#endif
