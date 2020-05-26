#ifndef DVIEW_LOCALDATABASEENCAPSULATEDDOCUMENTDAL_H
#define DVIEW_LOCALDATABASEENCAPSULATEDDOCUMENTDAL_H

#include "localdatabasebasedal.h"

#include <QHash>

namespace dview {

class DicomMask;
class DICOMSource;
class EncapsulatedDocument;
class PacsDevice;

 
                                                                                                                                      
  
class LocalDatabaseEncapsulatedDocumentDAL : public LocalDatabaseBaseDAL {

public:

    LocalDatabaseEncapsulatedDocumentDAL(DatabaseConnection &databaseConnection);

    
    bool insert(const EncapsulatedDocument *document);

    
    bool update(const EncapsulatedDocument *document);

    
    
    bool del(const DicomMask &mask);

    
    
    QList<EncapsulatedDocument*> query(const DicomMask &mask);

    
    
    int count(const DicomMask &mask);

    
    bool exists(const QString &sopInstanceUid);

private:

    
    void bindValues(QSqlQuery &query, const EncapsulatedDocument *document);

    
    EncapsulatedDocument* getEncapsulatedDocument(const QSqlQuery &query);

    
    
    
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
