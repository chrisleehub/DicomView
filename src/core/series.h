#ifndef DVIEWSERIES_H
#define DVIEWSERIES_H

#include <QObject>
#include <QString>
#include <QSet>
#include <QDateTime>
#include <QPixmap>
#include "identifier.h"
#include "dicomsource.h"

namespace dview {

class EncapsulatedDocument;
class Volume;
class Image;
class Study;

 
                                               

                                                                                                                           
                                                                  
   
class Series : public QObject {
Q_OBJECT
public:
    Series(QObject *parent = 0);
    ~Series();

    
    void setInstanceUID(QString uid);
    QString getInstanceUID() const;

    
    void setSOPClassUID(QString sopClassUID);
    QString getSOPClassUID() const;

    
    void setModality(QString modality);
    QString getModality() const;

    
    void setSeriesNumber(QString number);
    QString getSeriesNumber() const;

    
    void setFrameOfReferenceUID(QString uid);
    QString getFrameOfReferenceUID() const;

    
    void setPositionReferenceIndicator(QString position);
    QString getPositionReferenceIndicator() const;

    
    void setDescription(QString description);
    QString getDescription() const;

    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    
    void setPatientPosition(QString position);
    QString getPatientPosition() const;

    
    void setProtocolName(QString protocolName);
    QString getProtocolName() const;

    
    
    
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

    
    void setInstitutionName(QString institutionName);
    QString getInstitutionName() const;

    
    void setBodyPartExamined(QString bodyPart);
    QString getBodyPartExamined() const;

    
    void setViewPosition(QString viewPosition);
    QString getViewPosition() const;

    
    void setManufacturer(QString manufactures);
    QString getManufacturer() const;

    
    void setRetrievedDate(QDate date);
    void setRetrievedTime(QTime time);
    QDate getRetrievedDate() const;
    QTime getRetrievedTime() const;

    
    void setParentStudy(Study *study);
    Study* getParentStudy() const;

    
    
    bool addImage(Image *image);

    
    
    
    bool imageExists(const QString &identifier);

    
    QList<Image*> getImages() const;
    void setImages(QList<Image*> imageSet);

    
    
    int getNumberOfImages() const;

    
    
    int getNumberOfItems();

    
    void setNumberOfImages(int numberOfImages);

    
    bool hasImages() const;

    
    
    bool addEncapsulatedDocument(EncapsulatedDocument *document);
    
    bool encapsulatedDocumentExists(const QString &key) const;
    
    const QList<EncapsulatedDocument*>& getEncapsulatedDocuments() const;
    
    int getNumberOfEncapsulatedDocuments() const;
    
    
    void setNumberOfEncapsulatedDocuments(int numberOfEncapsulatedDocuments);
    
    bool hasEncapsulatedDocuments() const;

    
    void setImagesPath(QString imagesPath);
    QString getImagesPath() const;

    
    void setRequestedProcedureID(const QString &requestedProcedureID);
    QString getRequestedProcedureID() const;

    
    void setScheduledProcedureStepID(const QString &scheduledProcedureStepID);
    QString getScheduledProcedureStepID() const;

    
    void setPerformedProcedureStepStartDate(const QString &startDate);
    QString getPerformedProcedureStepStartDate() const;

    
    void setPerformedProcedureStepStartTime(const QString &startTime);
    QString getPerformedProcedureStepStartTime() const;

    
    void setLaterality(const QChar &laterality);
    QChar getLaterality() const;

    
    void setDICOMSource(const DICOMSource &seriesDICOMSource);
    
    DICOMSource getDICOMSource() const;


    
    
    Volume* getVolume(Identifier id) const;

    
    
    
    Volume* getFirstVolume() const;

    
    
    Identifier addVolume(Volume *volume);

    
    QList<Volume*> getVolumesList();

    
    int getNumberOfVolumes();

    
    QList<Identifier> getVolumesIDList() const;

    
    QStringList getImagesPathList();

    
    bool isSelected() const;

    QString toString(bool verbose = false);

    
    QPixmap getThumbnail();

    
    
    
    Image* getImageByIndex(int index) const;

    
    void setThumbnail(QPixmap seriesThumbnail);

    
    
    
    
    
    
    
    bool isViewable() const;

    
    bool isCTLocalizer() const;

    
    bool isCTAttenuationCorrection() const;

    
    bool isMRSurvey() const;
    
    
    Volume* getVolumeOfImage(Image *image);

public slots:
    
    void select();
    void unSelect();
    void setSelectStatus(bool select);

private:
    
    
    
    int findImageIndex(const QString &identifier);

private:
    
    QString m_sopClassUID;

    

    
    
    QString m_modality;

    
    QString m_seriesInstanceUID;

    
    QString m_seriesNumber;

    
    QDate m_date;
    QTime m_time;

    
    
    
    QString m_institutionName;

    
    
    
    QString m_patientPosition;

    
    QString m_protocolName;

    
    QString m_description;

    
    
    
    
    QString m_frameOfReferenceUID;

    
    QString m_positionReferenceIndicator;

    
    
    
    
    QChar m_laterality;

    
    bool m_selected;

    
    QString m_imagesPath;

    
    
    QList<Identifier> m_volumesList;

    
    
    QList<Image*> m_imageSet;

    
    QList<EncapsulatedDocument*> m_encapsulatedDocumentSet;

    
    Study *m_parentStudy;

    
    QString m_bodyPartExamined;

    
    QString m_viewPosition;

    
    QString m_manufacturer;

    
    QDate m_retrievedDate;
    QTime m_retrieveTime;

    
    int m_numberOfImages;

    
    int m_numberOfEncapsulatedDocuments;

    
    QPixmap m_seriesThumbnail;

    
    QString m_requestedProcedureID;
    
    QString m_scheduledProcedureStepID;
    
    QString m_performedProcedureStepStartDate;
    
    QString m_performedProcedureStepStartTime;

    
    DICOMSource m_seriesDICOMSource;
};

}

#endif
