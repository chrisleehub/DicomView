#ifndef DVIEW_ENCAPSULATEDDOCUMENT_H
#define DVIEW_ENCAPSULATEDDOCUMENT_H

#include <QObject>

#include "dicomsource.h"

namespace dview {

class Series;

 
                                                                                        
  
class EncapsulatedDocument : public QObject {

    Q_OBJECT

public:

    explicit EncapsulatedDocument(QObject *parent = 0);
    virtual ~EncapsulatedDocument();

    
    const QString& getTransferSyntaxUid() const;
    
    void setTransferSyntaxUid(const QString &uid);

    
    const QString& getSopInstanceUid() const;
    
    void setSopInstanceUid(const QString &uid);

    
    const QString& getInstanceNumber() const;
    
    void setInstanceNumber(const QString &instanceNumber);

    
    const QString& getDocumentTitle() const;
    
    void setDocumentTitle(const QString &title);

    
    const QString& getMimeTypeOfEncapsulatedDocument() const;
    
    void setMimeTypeOfEncapsulatedDocument(const QString &mimeType);

    
    Series* getParentSeries() const;
    
    void setParentSeries(Series *series);

    
    const QString& getPath() const;
    
    void setPath(const QString &path);

    
    const DICOMSource& getDicomSource() const;
    
    void setDicomSource(const DICOMSource &dicomSource);

    
    QString getKeyIdentifier() const;

private:

    
    QString m_transferSyntaxUid;
    
    QString m_sopInstanceUid;
    
    QString m_instanceNumber;
    
    QString m_documentTitle;
    
    QString m_mimeTypeOfEncapsulatedDocument;

    
    Series *m_parentSeries;

    
    QString m_path;

    
    DICOMSource m_dicomSource;

};

} 

#endif 
