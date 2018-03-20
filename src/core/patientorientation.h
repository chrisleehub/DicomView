#ifndef DVIEWPATIENTORIENTATION_H
#define DVIEWPATIENTORIENTATION_H

#include <QString>

class QVector3D;

namespace dview {

class ImageOrientation;

 
                                                                                                                                       
                                                                                                                                     
                                                                                          
                                                                                                                                     
                                                                          
   
class PatientOrientation {
public:
    
    
    
    
    
    static const QString LeftLabel;
    static const QString RightLabel;
    static const QString PosteriorLabel;
    static const QString AnteriorLabel;
    static const QString HeadLabel;
    static const QString FeetLabel;

    
    
    bool setLabels(const QString &rowDirectionLabel, const QString &columnDirectionLabel, const QString &normalDirectionLabel = QString());
    
    
    
    bool setDICOMFormattedPatientOrientation(const QString &patientOrientation);
    
    
    QString getDICOMFormattedPatientOrientation() const;
    
    
    void setPatientOrientationFromImageOrientation(const ImageOrientation &imageOrientation);
    
    
    QString getRowDirectionLabel() const;
    QString getColumnDirectionLabel() const;
    QString getNormalDirectionLabel() const;
    
    
    
    
    
    
    static QString getOppositeOrientationLabel(const QString &label);

    
    bool operator==(const PatientOrientation &orientation) const;

private:
    
    
    bool validateDICOMFormattedPatientOrientationString(const QString &string);

    
    QString getOrientationLabelFromDirectionVector(const QVector3D &vector);

    
    
    QString getNthDirectionLabel(int i) const;

private:
    
    QString m_patientOrientationString;
};

} 

#endif
