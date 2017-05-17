#ifndef DVIEWTRANSFERFUNCTIONIO_H
#define DVIEWTRANSFERFUNCTIONIO_H

class QFile;
class QString;

namespace dview {

class TransferFunction;

 
                                                                         
                                                          

                                                                                 
                                         

        
           
           
       
             
       
       
         

                                                 
                                                                  
                                                   

                                                                
   
class TransferFunctionIO {

public:
    
    static TransferFunction* fromFile(QFile &file);
    
    static TransferFunction* fromFile(const QString &fileName);

    
    static TransferFunction* fromXmlFile(QFile &file);
    
    static TransferFunction* fromXmlFile(const QString &fileName);

    
    static void toFile(QFile &file, const TransferFunction &transferFunction);
    
    static void toFile(const QString &fileName, const TransferFunction &transferFunction);

    
    static void toXmlFile(QFile &file, const TransferFunction &transferFunction);
    
    static void toXmlFile(const QString &fileName, const TransferFunction &transferFunction);

private:
    
    TransferFunctionIO();
    ~TransferFunctionIO();

};

}

#endif
