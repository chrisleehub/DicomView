#ifndef DICOMMASKTODCMDATASET_H
#define DICOMMASKTODCMDATASET_H

class DcmDataset;
class DcmTagKey;
class QString;

namespace dview{

class DicomMask;


class DicomMaskToDcmDataset
{
public:
    
    DcmDataset* getDicomMaskAsDcmDataset(const DicomMask &dicomMask);

private:

    
    void addTagToDcmDatasetAsString(DcmDataset *dcmDataset, const DcmTagKey &dcmTagKey, const QString &tagValue);

    
    
    QString getQueryLevelFromDICOMMask(const DicomMask &dicomMask) const;

};
}

#endif 
