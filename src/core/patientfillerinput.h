#ifndef DVIEWPATIENTFILLERINPUT_H
#define DVIEWPATIENTFILLERINPUT_H

#include "dicomsource.h"

#include <QHash>

namespace dview {

class DICOMTagReader;
class Image;
class Patient;
class Series;

 
                                                                                                   
  
class PatientFillerInput {

public:
    PatientFillerInput();
    ~PatientFillerInput();

    
    const DICOMSource& getDICOMSource() const;
    
    void setDICOMSource(DICOMSource imagesDICOMSource);

    
    const DICOMTagReader* getDICOMFile() const;
    
    void setDICOMFile(const DICOMTagReader *dicomTagReader);

    
    const QString& getFile() const;
    
    void setFile(QString file);

    
    void addPatient(Patient *patient);
    
    Patient* getPatient(int index = 0) const;
    
    Patient* getPatientByID(const QString &id) const;
    
    int getNumberOfPatients() const;
    
    const QList<Patient*>& getPatientList() const;

    
    Series* getCurrentSeries() const;
    
    void setCurrentSeries(Series *series);

    
    const QList<Image*>& getCurrentImages() const;
    
    void setCurrentImages(const QList<Image*> &images, bool addToHistory = true);
    
    QList<QList<Image*>> getCurrentImagesHistory() const;

    
    bool currentSeriesContainsMultiframeImages() const;

    
    int getCurrentVolumeNumber() const;
    
    void setCurrentVolumeNumber(int volumeNumber);

    
    PatientFillerInput(const PatientFillerInput&) = delete;
    PatientFillerInput& operator =(const PatientFillerInput&) = delete;

private:
    
    DICOMSource m_imagesDICOMSource;

    
    const DICOMTagReader *m_dicomFile;

    
    QString m_file;

    
    QList<Patient*> m_patientList;

    
    Series *m_currentSeries;

    
    QList<Image*> m_currentImages;
    
    QHash<Series*, QList<QList<Image*>>> m_perSeriesCurrentImagesHistory;

    
    QHash<Series*, bool> m_seriesContainsMultiframeImages;

    
    QHash<Series*, int> m_perSeriesCurrentVolumeNumber;

};

}

#endif
