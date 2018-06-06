#include "extensionmediator.h"

namespace dview {

ExtensionMediator::ExtensionMediator(QObject *parent)
 : QObject(parent)
{
}

ExtensionMediator::~ExtensionMediator()
{
}

void ExtensionMediator::viewNewStudiesFromSamePatient(QWidget *extension, const QString &newStudyUID)
{
    Q_UNUSED(extension)
    Q_UNUSED(newStudyUID)
}

DicomEntityFlags ExtensionMediator::getSupportedDicomEntities() const
{
    return DicomEntity::Image;
}

};
