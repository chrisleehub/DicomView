#ifndef DVIEWDICOMDUMPDEFAULTTAGSRESTRICTION_H
#define DVIEWDICOMDUMPDEFAULTTAGSRESTRICTION_H

#include "dicomtag.h"
#include <QString>

namespace dview {

 
                                                                                       
   
class DICOMDumpDefaultTagsRestriction {

public:
    DICOMDumpDefaultTagsRestriction();

    ~DICOMDumpDefaultTagsRestriction();

    
    void setDICOMTag(const DICOMTag &dicomTag);

    
    DICOMTag getDICOMTag() const;

    
    void setValue(const QString &restrictionValue);

    
    QString getValue() const;

    
    void setOperator(const QString &restrictionOperator);

    
    QString getOperator() const;

    
    
    bool isValidValue(const QString &value) const;

private:
    DICOMTag m_dicomTag;
    QString m_value;
    QString m_operator;
};
}

#endif
