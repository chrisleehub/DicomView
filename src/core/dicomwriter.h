#ifndef DVIEWDICOMWRITER_H
#define DVIEWDICOMWRITER_H

#include <QString>

namespace dview {

class DICOMValueAttribute;
class DICOMSequenceAttribute;

 
                                                 
                                                                                                                   
                                                  
   
class DICOMWriter {

public:
    virtual ~DICOMWriter();

    
    static DICOMWriter* newInstance();

    
    void setPath(const QString &path);
    QString getPath();

    
    virtual void addValueAttribute(DICOMValueAttribute *attribute) = 0;

    
    virtual bool addSequenceAttribute(DICOMSequenceAttribute *attribute) = 0;

    
    virtual bool write() = 0;

protected:
    
    DICOMWriter(){}

private:
    QString m_path;

};

}

#endif 
