#ifndef DVIEWDICOMATTRIBUTE_H
#define DVIEWDICOMATTRIBUTE_H

class QString;

namespace dview {

class DICOMTag;

 
                                                          
   
class DICOMAttribute {

public:
    DICOMAttribute();

    virtual ~DICOMAttribute();

    
    void setTag(const DICOMTag &tag);
    DICOMTag* getTag();

    
    virtual bool isValueAttribute() = 0;

    
    virtual bool isSequenceAttribute() = 0;

    
    virtual QString toString(bool verbose = false) = 0;

private:
    
    DICOMTag *m_tag;

};

}

#endif
