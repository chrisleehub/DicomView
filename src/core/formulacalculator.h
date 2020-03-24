#ifndef DVIEWFORMULACALCULATOR_H
#define DVIEWFORMULACALCULATOR_H

namespace dview {

class Image;
class DICOMTagReader;

 
                                                                                                              

                                                                                                                              
                                                                                          

                                                                                          

                                                                                                                                        
                                                                                                                       
  
class FormulaCalculator {
public:
    FormulaCalculator();
    virtual ~FormulaCalculator();

    
    virtual bool canCompute() = 0;

    
    
    virtual double compute() = 0;

    
    void setDataSource(Image *image);
    void setDataSource(DICOMTagReader *tagReader);

protected:
    
    Image *m_imageSource;
    DICOMTagReader *m_tagReaderSource;
};

} 

#endif
