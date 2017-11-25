#ifndef DVIEWDICOMTAG_H
#define DVIEWDICOMTAG_H

#include <QString>

namespace dview {

 
                                        
                                                                        
   
class DICOMTag {

public:
    DICOMTag();
    DICOMTag(unsigned int group, unsigned int element);
    DICOMTag(DICOMTag *tag);

    ~DICOMTag();

    
    void setGroup(unsigned int group);
    unsigned int getGroup() const;

    
    void setElement(unsigned int element);
    unsigned int getElement() const;

    
    void setName(const QString &name);
    QString getName() const;

    
    QString getKeyAsQString() const;

    
    bool operator==(const DICOMTag &tag) const;
    
    bool operator!=(const DICOMTag &tag) const;
    
    bool operator<(const DICOMTag &tag) const;

private:
    unsigned int m_group;
    unsigned int m_element;
    QString m_name;
};

}

#endif 
