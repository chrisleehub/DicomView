#ifndef DVIEWDICOMSEQUENCEATTRIBUTE_H
#define DVIEWDICOMSEQUENCEATTRIBUTE_H

#include "dicomattribute.h"

#include <QList>

class QString;

namespace dview {

class DICOMSequenceItem;

 
                                                                                                                                                     
                             
   
class DICOMSequenceAttribute : public DICOMAttribute {

public:
    DICOMSequenceAttribute();

    ~DICOMSequenceAttribute();

    
    virtual bool isValueAttribute();

    
    virtual bool isSequenceAttribute();

    
    void addItem(DICOMSequenceItem *item);

    
    QList<DICOMSequenceItem*> getItems();

    
    QString toString(bool verbose = false);

private:
    
    QList<DICOMSequenceItem*> m_itemList;
};

}

#endif
