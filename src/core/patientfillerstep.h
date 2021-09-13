#ifndef DVIEWPATIENTFILLERSTEP_H
#define DVIEWPATIENTFILLERSTEP_H

namespace dview {

class PatientFillerInput;
class Series;

 
                                                                                       
  
class PatientFillerStep {

public:
    PatientFillerStep();
    virtual ~PatientFillerStep();

    
    void setInput(PatientFillerInput *input);

    
    
    virtual bool fillIndividually();

    
    virtual void postProcessing();

protected:
    
    static bool isImageSeries(const Series *series);
    
    static bool isKeyImageNoteSeries(const Series *series);
    
    static bool isPresentationStateSeries(const Series *series);

protected:
    
    PatientFillerInput *m_input;

};

}

#endif
