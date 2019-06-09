#ifndef DICOMSOURCE_H
#define DICOMSOURCE_H

#include <QStringList>

#include"pacsdevice.h"

namespace dview
{








class DICOMSource {
public:

    
    
    void addRetrievePACS(const PacsDevice &pacsDeviceToAdd);
    void removeRetrievePACS(const PacsDevice &pacsDeviceToRemove);

    
    QList<PacsDevice> getRetrievePACS() const;

    
    void addPACSDeviceFromDICOMSource(const DICOMSource &DICOMSourceToAdd);

    bool operator==(const DICOMSource &DICOMSourceToCompare);

private:
    
    
    
    bool isAddedSamePacsDevice(const PacsDevice &pacsDevice) const;

private:
    QList<PacsDevice> m_retrievePACS;
};
}
#endif
