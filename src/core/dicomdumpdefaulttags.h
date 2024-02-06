#ifndef DVIEWDICOMDUMPDEFAULTTAGS_H
#define DVIEWDICOMDUMPDEFAULTTAGS_H

#include "dicomtag.h"
#include "dicomdumpdefaulttagsrestriction.h"
#include <QString>
#include <QList>

namespace dview {

class DICOMTag;

 
                                                                                                              
   
class DICOMDumpDefaultTags {

public:
    DICOMDumpDefaultTags();

    ~DICOMDumpDefaultTags();

    
    void setSOPClassUID(const QString &sopClassUid);

    
    QString getSOPClassUID() const;

    
    void addRestriction(const DICOMDumpDefaultTagsRestriction &restriction);

    
    void addRestrictions(const QList<DICOMDumpDefaultTagsRestriction> &restrictionsList);

    
    QList<DICOMDumpDefaultTagsRestriction> getRestrictions() const;

    
    int getNumberOfRestrictions() const;

    
    void addTagToShow(const DICOMTag &dicomTag);

    
    void addTagsToShow(const QList<DICOMTag> &tagsToShow);

    
    QList<DICOMTag> getTagsToShow() const;

private:
    QString m_SOPClassUID;
    QList<DICOMDumpDefaultTagsRestriction> m_restrictions;
    QList<DICOMTag> m_tagsToShow;
};

}

#endif
