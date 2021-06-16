#ifndef DICOMMASK
#define DICOMMASK

#include <QString>
#include <QDate>
#include <QTime>

 
                                                                                                     
                                                                                                                             

                                                                                                                                                                          
                                                                                                                                                                                    
   
namespace dview {

class Study;
class Series;
class Image;

class DicomMask {
public:
    DicomMask();

    
    
    void setPatientName(const QString &patientName);

    
    void setPatientBirth(const QDate &minimumDate, const QDate &maximumDate);

    
    
    
    void setPatientSex(const QString &patientSex);

    
    void setPatientID(const QString &patientID);

    
    
    
    void setPatientAge(const QString &patientAge);

    
    
    
    void setStudyID(const QString &studyID);

    
    
    void setStudyDate(const QDate &minimumDate, const QDate &maximumDate);

    
    
    
    void setStudyDescription(const QString &studyDescription);

    
    
    
    void setStudyModality(const QString &studyModality);

    
    
    void setStudyTime(const QTime &studyTimeMinimum, const QTime &studyTimeMaximum);

    
    
    
    void setStudyInstanceUID(const QString &studyInstanceUID);

    
    
    
    void setAccessionNumber(const QString &accessionNumber);

    
    
    
    void setReferringPhysiciansName(const QString &physiciansName);

    
    
    
    QString getStudyInstanceUID() const;

    
    QString getPatientID() const;

    
    QString getPatientName() const;

    
    QDate getPatientBirthMinimum() const;
    QDate getPatientBirthMaximum() const;
    QString getPatientBirthRangeAsDICOMFormat() const;

    
    
    QString getPatientAge() const;

    
    
    QString getPatientSex() const;

    
    
    QString getStudyID() const;

    
    
    QDate getStudyDateMinimum() const;
    QDate getStudyDateMaximum() const;

    
    QString getStudyDateRangeAsDICOMFormat() const;

    
    
    QString getStudyDescription() const;

    
    
    QString getStudyModality() const;

    
    
    QTime getStudyTimeMinimum() const;
    QTime getStudyTimeMaximum() const;
    QString getStudyTimeRangeAsDICOMFormat() const;

    
    
    QString getAccessionNumber() const;

    
    
    QString getReferringPhysiciansName() const;

    
    
    
    void setSeriesNumber(const QString &seriesNumber);

    
    
    void setSeriesDate(const QDate &minimumDate, const QDate &maximumDate);

    
    
    void setSeriesTime(const QTime &minimumTime, const QTime &maximumTime);

    
    
    
    void setSeriesDescription(const QString &seriesDescription);

    
    
    
    void setSeriesModality(const QString &seriesModality);

    
    
    
    void setSeriesProtocolName(const QString &protocolName);

    
    
    
    void setSeriesInstanceUID(const QString &seriesInstanceUID);

    
    
    
    
    
    void setRequestAttributeSequence(const QString &procedureID, const QString &procedureStepID);

    
    
    
    void setPPSStartDate(const QDate &minimumDate, const QDate &maximumDate);

    
    
    
    void setPPStartTime(const QTime &minimumTime, const QTime &maximumTime);

    
    
    QString getSeriesNumber() const;

    
    QDate getSeriesDateMinimum() const;
    QDate getSeriesDateMaximum() const;
    QString getSeriesDateRangeAsDICOMFormat() const;

    
    
    QTime getSeriesTimeMinimum() const;
    QTime getSeriesTimeMaximum() const;
    QString getSeriesTimeRangeAsDICOMFormat() const;

    
    
    QString getSeriesDescription() const;

    
    
    QString getSeriesModality() const;

    
    
    QString getSeriesProtocolName() const;

    
    
    QString getSeriesInstanceUID() const;

    
    
    QString getRequestedProcedureID() const;

    
    
    QString getScheduledProcedureStepID() const;

    
    
    QDate getPPSStartDateMinimum() const;
    QDate getPPSStartDateMaximum() const;
    QString getPPSStartDateAsRangeDICOMFormat() const;

    
    
    QTime getPPSStartTimeMinimum() const;
    QTime getPPSStartTimeMaximum() const;
    QString getPPSStartTimeAsRangeDICOMFormat() const;

    
    
    
    void setImageNumber(const QString &imageNumber);

    
    
    
    void setSOPInstanceUID(const QString &SOPInstanceUID);

    
    
    QString getImageNumber() const;

    
    
    QString getSOPInstanceUID() const;

    bool operator ==(const DicomMask &mask);

    
    
    DicomMask operator +(const DicomMask &mask);

    
    
    
    
    
    
    
    QString getFilledMaskFields() const;

    
    bool isEmpty();

    
    
    
    
    static DicomMask fromStudy(Study *study, bool &ok);
    static DicomMask fromSeries(Series *series, bool &ok);
    static DicomMask fromImage(Image *image, bool &ok);

private:

    
    QString getDateOrTimeRangeAsDICOMFormat(const QString &minimumDateTime, const QString &maximumDateTime) const;

private:
    static const QString DateFormatAsString;
    static const QString TimeFormatAsString;

    
    
    

    QString m_patientID;
    QString m_patientName;
    QString m_patientBirthMinimum;
    QString m_patientBirthMaximum;
    QString m_patientSex;
    QString m_patientAge;
    QString m_studyID;
    QString m_studyDateMinimum;
    QString m_studyDateMaximum;
    QString m_studyTimeMinimum;
    QString m_studyTimeMaximum;
    QString m_studyDescription;
    QString m_studyModality;
    QString m_studyInstanceUID;
    QString m_accessionNumber;
    QString m_referringPhysiciansName;
    QString m_seriesNumber;
    QString m_seriesDateMinimum;
    QString m_seriesDateMaximum;
    QString m_seriesTimeMinimum;
    QString m_seriesTimeMaximum;
    QString m_seriesModality;
    QString m_seriesDescription;
    QString m_seriesProtocolName;
    QString m_seriesInstanceUID;
    QString m_requestedProcedureID;
    QString m_scheduledProcedureStepID;
    QString m_PPSStartDateMinimum;
    QString m_PPSStartDateMaximum;
    QString m_PPSStartTimeMinimum;
    QString m_PPSStartTimeMaximum;
    QString m_SOPInstanceUID;
    QString m_imageNumber;
};

} 
#endif
