#ifndef DVIEWVOLUMEREPOSITORY_H
#define DVIEWVOLUMEREPOSITORY_H

#include "repository.h"
#include "volume.h"
#include "identifier.h"

#include <QObject>

namespace dview {

 
                                                                                                                   
                                                                                                             
                                           

                                                                                                                      
                                                                                                        

            

         
                                 
       
                                                
                                                           
       
                                                         
            
   
class VolumeRepository : public Repository<Volume> {
Q_OBJECT
public:
    
    
    Identifier addVolume(Volume *model);

    
    Volume* getVolume(Identifier id);

    
    void deleteVolume(Identifier id);

    
    int getNumberOfVolumes();

    
    static VolumeRepository* getRepository()
    {
        static VolumeRepository repository;
        return &repository;
    }

    
    ~VolumeRepository(){};

signals:
    void itemAdded(Identifier id);
    void itemRemoved(Identifier id);

private:
    
    VolumeRepository();
};

}

#endif
