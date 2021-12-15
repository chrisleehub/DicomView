#ifndef DVIEW_LOCALDATABASEVOILUTDAL_H
#define DVIEW_LOCALDATABASEVOILUTDAL_H

#include "localdatabasebasedal.h"

namespace dview {

class DicomMask;
class Image;
class VoiLut;

 
                                                                                       
  
class LocalDatabaseVoiLutDAL : public LocalDatabaseBaseDAL
{
public:
    LocalDatabaseVoiLutDAL(DatabaseConnection &databaseConnection);

    
    bool insert(const VoiLut &voiLut, const Image *image);

    
    bool del(const DicomMask &mask);

    
    QList<VoiLut> query(const DicomMask &mask);

};

} 

#endif 
