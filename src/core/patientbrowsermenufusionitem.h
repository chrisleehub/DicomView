#ifndef DVIEW_PATIENTBROWSERMENUFUSIONITEM_H
#define DVIEW_PATIENTBROWSERMENUFUSIONITEM_H

#include "patientbrowsermenubasicitem.h"

namespace dview {


class PatientBrowserMenuFusionItem : public PatientBrowserMenuBasicItem
{
public:
    PatientBrowserMenuFusionItem(QObject *parent = 0);

    virtual QString getType();
};

} 

#endif 
