#ifndef DVIEWPATIENT_H
#define DVIEWPATIENT_H

#include <QObject>
#include <QString>
#include <QDate>
#include "study.h"

namespace dview {

 
                                                                                  
                                                                               
   
class Patient : public QObject {
Q_OBJECT
public:
    
    enum PatientsSimilarity { SamePatients, DifferentPatients, SamePatientIDsDifferentPatientNames, SamePatientNamesDifferentPatientIDs };

    Patient(QObject *parent = 0);

    
    Patient(const Patient &patient, QObject *parent = 0);
    ~Patient();

    
    void setFullName(const QString &name);
    QString getFullName() const;

    
    void setID(const QString &id);
    QString getID() const;

    
    void setDatabaseID(qlonglong databaseID);
    qlonglong getDatabaseID() const;

    
    void setBirthDate(int day, int month, int year);
    void setBirthDate(const QString &date);
    QString getBirthDateAsString();
    QDate getBirthDate() const;
    int getDayOfBirth();
    int getMonthOfBirth();
    int getYearOfBirth();

    
    void setSex(const QString &sex);
    QString getSex() const;

    
    
    bool addStudy(Study *study);

    
    void removeStudy(const QString &uid);

    
    Study* getStudy(const QString &uid);

    
    bool studyExists(const QString &uid);

    
    int getNumberOfStudies();

    
    QList<Study*> getStudies(Study::StudySortType sortCriteria = Study::RecentStudiesFirst) const;

    
    QList<Study*> getStudiesByModality(const QString &modality);
    
    
    QStringList getModalities() const;
    
    
    Series* getSeries(const QString &uid);

    
    QList<Series*> getSelectedSeries();
    
    
    QList<Volume*> getVolumesList();

    
    int getNumberOfVolumes();

    
    bool hasFile(const QString &filename);

    
    Patient& operator =(const Patient &patient);

    
    
    
    Patient operator+(const Patient &patient);
    Patient operator+=(const Patient &patient);

    
    
    Patient::PatientsSimilarity compareTo(const Patient *patient) const;

    
    
    QString toString() const;

    
    
    
    void setSelectedSeries(const QString &selectedSeriesUID);

signals:
    
    void studyAdded(Study*);

    
    void studyRemoved(Study*);

private:
    
    
    void copyPatientInformation(const Patient *patient);

    
    
    void insertStudy(Study *study);

    
    
    
    int findStudyIndex(const QString &uid);

    
    
    void patientFusionLogMessage(const Patient &patient);

    
    QString getCleanName() const;

private:
    
    
    

    
    QString m_fullName;

    
    QString m_patientID;

    
    qlonglong m_databaseID;

    
    QDate m_birthDate;

    
    QString m_sex;

    
    
    
    bool m_identityIsRemoved;

    
    QList<Study*> m_studiesList;
};

}

#endif
