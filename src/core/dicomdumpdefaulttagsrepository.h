#ifndef DVIEWDICOMDUMPDEFAULTTAGSREPOSITORY_H
#define DVIEWDICOMDUMPDEFAULTTAGSREPOSITORY_H

#include "repository.h"
#include "dicomdumpdefaulttags.h"

namespace dview {

 
                                                                
                                                               
   
class DICOMDumpDefaultTagsRepository : public Repository<DICOMDumpDefaultTags> {

public:
    
    static DICOMDumpDefaultTagsRepository* getRepository()
    {
        static DICOMDumpDefaultTagsRepository dicomRepository;
        return &dicomRepository;
    }

    ~DICOMDumpDefaultTagsRepository();

private:
    
    DICOMDumpDefaultTagsRepository();
};

}

#endif
