#ifndef DVIEW_ANATOMICALPLANE_H
#define DVIEW_ANATOMICALPLANE_H

class QString;

namespace dview {

class PatientOrientation;

 
                                                                                     
  
class AnatomicalPlane {
public:
    
    enum Plane { Axial, Sagittal, Coronal, Oblique, NotAvailable };

    AnatomicalPlane(Plane plane = Axial);

    
    QString getLabel() const;

    
    static QString getLabelFromPatientOrientation(const PatientOrientation &orientation);

    
    static AnatomicalPlane getPlaneFromPatientOrientation(const PatientOrientation &orientation);

    
    PatientOrientation getDefaultRadiologicalOrienation() const;

    
    operator Plane() const;

private:
    Plane m_plane;

};

} 

#endif
