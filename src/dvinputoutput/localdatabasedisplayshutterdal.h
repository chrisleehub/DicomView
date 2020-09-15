#ifndef DVIEWLOCALDATABASEDISPLAYSHUTTERDAL_H
#define DVIEWLOCALDATABASEDISPLAYSHUTTERDAL_H

#include "localdatabasebasedal.h"

namespace dview {

class DicomMask;
class DisplayShutter;
class Image;

 
                                                                                                       
  
class LocalDatabaseDisplayShutterDAL : public LocalDatabaseBaseDAL {

public:
    LocalDatabaseDisplayShutterDAL(DatabaseConnection &databaseConnection);

    
    bool insert(const DisplayShutter &shutter, const Image *shuttersImage);

    
    bool del(const DicomMask &mask);

    
    QList<DisplayShutter> query(const DicomMask &mask);

};

} 

#endif
