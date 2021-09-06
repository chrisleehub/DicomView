#ifndef DVIEWLOCALDATABASEMANAGER_H
#define DVIEWLOCALDATABASEMANAGER_H

#include <QObject>

class QSqlError;

namespace dview {

class DicomMask;
class EncapsulatedDocument;
class Image;
class Patient;
class Series;
class Study;

 
                                                                                                    
  
class LocalDatabaseManager : public QObject {

Q_OBJECT

public:
    
    enum LastError { Ok, DatabaseLocked, DatabaseCorrupted, SyntaxErrorSQL, DeletingFilesError, DatabaseError, PatientInconsistent };

    
    static QString getDatabaseFilePath();
    
    static QString getCachePath();
    
    static QString getStudyPath(const QString &studyInstanceUID);

    LocalDatabaseManager();

    
    void save(Series *series);

    
    QList<Patient*> queryPatients(const DicomMask &mask);
    
    
    QList<Patient*> queryPatientsAndStudies(const DicomMask &mask);
    
    QList<Study*> queryStudies(const DicomMask &mask);
    
    
    QList<Series*> querySeries(DicomMask mask);
    
    QList<Image*> queryImages(const DicomMask &mask);
    
    QList<EncapsulatedDocument*> queryEncapsulatedDocuments(const DicomMask &mask);

    
    
    Patient* retrieve(const DicomMask &mask);

    
    bool studyExists(const QString &studyInstanceUID);

    
    void deleteStudy(const QString &studyInstanceUID);
    
    void deleteSeries(const QString &studyInstanceUID, const QString &seriesInstanceUID);

    
    
    void deleteOldStudies();

    
    void compact();

    
    int getDatabaseRevision();
    
    void setDatabaseRevision(int databaseRevision);

    
    
    
    bool thereIsAvailableSpaceOnHardDisk();

    
    
    
    void setStudyBeingRetrieved(const QString &studyInstanceUID);
    
    
    void setNoStudyBeingRetrieved();
    
    
    bool isAStudyBeingRetrieved() const;
    
    
    
    void deleteStudyBeingRetrieved();

    
    LastError getLastError() const;

public slots:
    
    void save(Patient *patient);

signals:
    
    void studyWillBeDeleted(const QString &studyInstanceUID);

private:
    
    void freeUpSpaceDeletingStudies(quint64 megbytesToFreeUp);

    
    QList<Study*> getAllStudiesOrderedByLastAccessDate();

    
    void deleteStudyFromHardDisk(const QString &studyInstanceUID);
    
    void deleteSeriesFromHardDisk(const QString &studyInstanceUID, const QString &seriesInstanceUID);

    
    void setLastError(const QSqlError &error);

private:
    
    
    static QDate LastAccessDateSelectedStudies;

    
    LastError m_lastError;

};

}

#endif
