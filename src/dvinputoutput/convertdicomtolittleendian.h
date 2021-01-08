#ifndef DVIEWCONVERTDICOMTOLITTLEENDIAN_H
#define DVIEWCONVERTDICOMTOLITTLEENDIAN_H

class QString;

namespace dview {

class Status;

 
                                                                                             
   
class ConvertDicomToLittleEndian {
public:
    ConvertDicomToLittleEndian();

    
    
    
    
    Status convert(QString inputFile, QString outputFile);

    ~ConvertDicomToLittleEndian();
};

}

#endif
