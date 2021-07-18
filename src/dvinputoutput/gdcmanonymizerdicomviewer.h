#ifndef GDCMANONYMIZERDICOMVIEWER_H
#define GDCMANONYMIZERDICOMVIEWER_H

#include <gdcmFile.h>
#include <gdcmSubject.h>
#include <gdcmEvent.h>
#include <gdcmSmartPointer.h>
#include <gdcmWriter.h>

namespace gdcm
{

class TagPath;
class IOD;

class gdcmAnonymizerDicomviewer : public gdcm::Subject
{
public:

    gdcmAnonymizerDicomviewer():F(new File) {}
    ~gdcmAnonymizerDicomviewer();

    
    
    bool Empty(Tag const &t);
    
    

    
    bool Remove(Tag const &t);
    
    

    
    
    bool Replace(Tag const &t, const char *value);

    
    
    bool Replace(Tag const &t, const char *value, VL const &vl);
    
    

    
    bool RemovePrivateTags();

    
    bool RemoveGroupLength();

    
    bool RemoveRetired();

    
    

    
    void SetFile(const File &f) { F = f; }
    
    File& GetFile() { return *F; }

    
    
    
    
    bool BasicApplicationLevelConfidentialityProfile(bool deidentify = true);

    
    static SmartPointer<gdcmAnonymizerDicomviewer> New() { return new gdcmAnonymizerDicomviewer; }

    
    static std::vector<Tag> GetBasicApplicationLevelConfidentialityProfileAttributes();

protected:
    
    bool BALCPProtect(DataSet &ds, Tag const &tag, const IOD &iod);
    bool CanEmptyTag(Tag const &tag, const IOD &iod) const;
    void RecurseDataSet(DataSet &ds);

private:
    bool BasicApplicationLevelConfidentialityProfile1();
    bool CheckIfSequenceContainsAttributeToAnonymize(File const &file, SequenceOfItems *sqi) const;

private:
    
    SmartPointer<File> F;
};

 
                             
                                                  
                                                      
  

} 

#endif 
