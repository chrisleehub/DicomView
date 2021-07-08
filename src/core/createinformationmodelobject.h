#ifndef CREATEINFORMATIONMODELOBJECT_H
#define CREATEINFORMATIONMODELOBJECT_H

namespace dview {

class Patient;
class Study;
class Series;
class Image;
class DICOMTagReader;

 
                                                                
   
class CreateInformationModelObject {

public:
    
    static Patient* createPatient(const DICOMTagReader *dicomTagReader);

    
    static Study* createStudy(const DICOMTagReader *dicomTagReader);

    
    static Series* createSeries(const DICOMTagReader *dicomTagReader);

    
    static Image* createImage(const DICOMTagReader *dicomTagReader);

};

};  

#endif
