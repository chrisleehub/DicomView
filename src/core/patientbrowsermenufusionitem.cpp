#include "patientbrowsermenufusionitem.h"

namespace dview {

PatientBrowserMenuFusionItem::PatientBrowserMenuFusionItem(QObject *parent)
: PatientBrowserMenuBasicItem(parent)
{
}

QString PatientBrowserMenuFusionItem::getType()
{
    return "FusionItem";
}

} 
