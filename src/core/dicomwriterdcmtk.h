#ifndef DVIEWDICOMWRITERDCMTK_H
#define DVIEWDICOMWRITERDCMTK_H

#include "dicomwriter.h"

class DcmDataset;
class DcmSequenceOfItems;
class DcmFileFormat;

namespace dview {

 
                                                       
   
class DICOMWriterDCMTK : public DICOMWriter {

public:
    DICOMWriterDCMTK();

    ~DICOMWriterDCMTK();

    
    virtual void addValueAttribute(DICOMValueAttribute *attribute);

    
    virtual bool addSequenceAttribute(DICOMSequenceAttribute *attribute);

    
    virtual bool write();

private:
    
    DcmSequenceOfItems* generateDcmSequenceOfItems(DICOMSequenceAttribute *sequenceAttribute);

private:
    DcmFileFormat *m_fileFormat;
};

}

#endif 
