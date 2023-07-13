#ifndef DVIEWEXTENSIONCONTEXT_H
#define DVIEWEXTENSIONCONTEXT_H

#include "dicomentityflags.h"

#include <QStringList>

namespace dview {

class Patient;
class Study;
class Volume;

 
                                                                                                                                                                  
   
class ExtensionContext {
public:
    ExtensionContext();

    ~ExtensionContext();

    
    Patient* getPatient() const;
    void setPatient(Patient *patient);

    
    
    
    Volume* getDefaultVolume() const;

    
    
    DicomEntityFlags getDicomEntities(QList<Study*> studies = {}) const;

private:
    Patient* m_patient;

    QStringList m_defaultSelectedStudies;
    QStringList m_defaultSelectedSeries;
};

}

#endif
