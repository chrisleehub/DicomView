#ifndef DVIEWLOCALDATABASEIMAGEDAL_H
#define DVIEWLOCALDATABASEIMAGEDAL_H

#include "localdatabasebasedal.h"

#include <QHash>

class QVector2D;

namespace dview {

class DicomMask;
class DICOMSource;
class Image;
class PacsDevice;

 
                                                                                                       
  
class LocalDatabaseImageDAL : public LocalDatabaseBaseDAL {

public:
    LocalDatabaseImageDAL(DatabaseConnection &databaseConnection);

    
    bool insert(const Image *image);

    
    bool update(const Image *image);

    
    
    bool del(const DicomMask &mask);

    
    
    QList<Image*> query(const DicomMask &mask);

    
    
    int count(const DicomMask &mask);

    
    bool exists(const QString &sopInstanceUid, int frameNumber);

private:
    
    void bindValues(QSqlQuery &query, const Image *image);

    
    Image* getImage(const QSqlQuery &query);

    
    
    
    QVariant getDatabasePacsId(const DICOMSource &dicomSource);

    
    
    QVariant getDatabasePacsId(const PacsDevice &pacsDevice);

    
    DICOMSource getDicomSource(const QVariant &retrievedPacsId);

    
    
    PacsDevice getPacsDevice(qlonglong retrievedPacsId);

private:
    
    QHash<QString, QVariant> m_databasePacsIdCache;

    
    QHash<qlonglong, PacsDevice> m_pacsDeviceCache;

};

}

#endif
