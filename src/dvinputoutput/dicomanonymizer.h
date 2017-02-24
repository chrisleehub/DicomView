#ifndef DVIEWDICOMANONYMIZER_H
#define DVIEWDICOMANONYMIZER_H

#include <QHash>
#include <QString>

#include "gdcmanonymizerdicomviewer.h"

class QString;

namespace dview {

 
                                                                                                                                             
                                                                                                                                               
                                                                                                                                              
                                                                                                                                                              

                                                                                                          
   
class DICOMAnonymizer {

public:
    DICOMAnonymizer();
    ~DICOMAnonymizer();

    
    bool anonymyzeDICOMFilesDirectory(const QString &directoryPath);

    
    
    
    
    bool anonymizeDICOMFile(const QString &inputPathFile, const QString &outputPathFile);

    
    
    void setPatientNameAnonymized(const QString &patientNameAnonymized);
    QString getPatientNameAnonymized() const;

    
    
    
    
    void setReplacePatientIDInsteadOfRemove(bool replace);
    bool getReplacePatientIDInsteadOfRemove();

    
    
    void setReplaceStudyIDInsteadOfRemove(bool replace);
    bool getReplaceStudyIDInsteadOfRemove();

    
    
    
    void setRemovePrivateTags(bool removePritaveTags);
    bool getRemovePrivateTags();

private:
    
    void initializeGDCM();

    
    
    QString getAnonimyzedPatientID(const QString &originalPatientID);

    
    
    QString getAnonymizedStudyID(const QString &originalStudyInstanceUID);

    
    QString readTagValue(gdcm::File *gdcmFile, gdcm::Tag) const;

private:
    QString m_patientNameAnonymized;
    bool m_replacePatientIDInsteadOfRemove;
    bool m_replaceStudyIDInsteadOfRemove;
    bool m_removePritaveTags;

    QHash<QString, QString> m_hashOriginalPatientIDToAnonimyzedPatientID;
    QHash<QString, QString> m_hashOriginalStudyInstanceUIDToAnonimyzedStudyID;

    gdcm::gdcmAnonymizerDicomviewer *m_gdcmAnonymizer;
};

};

#endif
