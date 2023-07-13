#ifndef DVIEWVOLUMEBUILDERFROMCAPTURES_H
#define DVIEWVOLUMEBUILDERFROMCAPTURES_H

#include "volumebuilder.h"


class vtkImageData;
class vtkImageAppend;

namespace dview {

class Study;

 
                                                                                                                           
                                                                                                                                
                                                                                                                             
                                                                                                     

                                                                                                                           
                                                                                                                 
                                                      

                                                                                                                                  
                                                                                                                              
           
   
class VolumeBuilderFromCaptures : public VolumeBuilder {
public:
    VolumeBuilderFromCaptures();

    ~VolumeBuilderFromCaptures();

    
    
    
    void addCapture(vtkImageData *data);

    
    
    Volume* build();

    
    void setParentStudy(Study *study);

    
    
    
    
    bool setModality(QString modality);

private:
    
    vtkImageAppend *m_vtkImageAppend;

    
    Study *m_parentStudy;

    
    QString m_modality;

};

};  

#endif 
