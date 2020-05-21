#ifndef DVIEWSTUDY_H
#define DVIEWSTUDY_H

#include <QObject>
#include <QString>
#include <QDateTime>
#include "series.h"
#include "dicomsource.h"

namespace dview {

class Patient;

 
                                              
   
class Study : public QObject {
Q_OBJECT
public:
    
    enum StudySortType { RecentStudiesFirst, OlderStudiesFirst };
    
    Study(Patient *parentPatient = 0, QObject *parent = 0);
    ~Study();

    
    void setParentPatient(Patient *patient);
    Patient* getParentPatient() const;

    
    void setInstanceUID(QString uid);
    QString getInstanceUID() const;

    
    void setID(QString id);
    QString getID() const;

    
    void setAccessionNumber(QString accessionNumber);
    QString getAccessionNumber() const;

    
    void setDescription(QString description);
    QString getDescription() const;

    
    void setPatientAge(const QString &age);

    
    QString getPatientAge() const;

    
    QString getCalculatedPatientAge() const;

    
    void setWeight(double weight);
    double getWeight() const;

    
    void setHeight(double height);
    double getHeight() const;

    
    void addModality(const QString &modality);

    
    
    QString getModalitiesAsSingleString() const;

    
    
    QStringList getModalities() const;

    
    void setReferringPhysiciansName(QString referringPhysiciansName);
    QString getReferringPhysiciansName() const;

    
    
    
    bool setDateTime(int day, int month, int year, int hour, int minute, int second = 0);
    bool setDateTime(QString date, QString time);
    bool setDate(int day, int month, int year);
    bool setDate(QString date);
    bool setDate(QDate date);
    bool setTime(int hour, int minute, int second = 0);
    bool setTime(QString time);
    bool setTime(QTime time);
    QDate getDate() const;
    QString getDateAsString();
    QTime getTime() const;
    QString getTimeAsString();
    QDateTime getDateTime() const;

    
    void setRetrievedDate(QDate date);
    void setRetrievedTime(QTime time);
    QDate getRetrievedDate() const;
    QTime getRetrievedTime() const;

    
    void setInstitutionName(const QString &institution);
    QString getInstitutionName() const;

    
    bool addSeries(Series *series);

    
    void removeSeries(QString uid);

    
    Series* getSeries(QString uid);

    
    
    
    bool seriesExists(QString uid);

    
    QList<Series*> getSelectedSeries();

    
    int getNumberOfSeries();

    
    QList<Series*> getSeries() const;

    
    QList<Series*> getViewableSeries();
    
    
    QList<Volume*> getVolumesList();

    
    int getNumberOfVolumes();

    
    DICOMSource getDICOMSource() const;
    
    void setDICOMSource(const DICOMSource &studyDICOMSource);

    QString toString();

    
    bool operator<(const Study &study);
    bool operator>(const Study &study);

    
    static QList<Study*> sortStudies(const QList<Study*> &studiesList, StudySortType sortCriteria);

private:
    
    
    
    void insertSeries(Series *series);

    
    
    
    int findSeriesIndex(QString uid);

private:
    

    
    QString m_studyInstanceUID;

    
    QStringList m_modalities;

    
    QDate m_date;
    QTime m_time;

    
    QString m_studyID;

    
    QString m_accessionNumber;

    
    QString m_description;

    
    

    
    QString m_age;

    
    double m_height;

    
    double m_weight;

    
    QString m_referringPhysiciansName;

    
    QDate m_retrievedDate;
    QTime m_retrieveTime;

    
    QString m_institutionName;

    
    QList<Series*> m_seriesSet;

    
    Patient *m_parentPatient;

    
    DICOMSource m_studyDICOMSource;
};

}

#endif
