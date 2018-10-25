#ifndef DVIEWDICOMVALUEATTRIBUTE_H
#define DVIEWDICOMVALUEATTRIBUTE_H

#include "dicomattribute.h"
#include <QVariant>

namespace dview {

 
                                                                                                         
   
class DICOMValueAttribute : public DICOMAttribute {

public:
    
    enum ValueRepresentation{ Unknown, String, ByteArray, Int, Uint, Float, Double, Date, Time };

    DICOMValueAttribute();

    ~DICOMValueAttribute();

    
    virtual bool isValueAttribute();

    
    virtual bool isSequenceAttribute();

    
    QString toString(bool verbose = false);

    
    void setValue(int value);
    void setValue(unsigned int value);
    void setValue(float value);
    void setValue(double value);
    void setValue(const QString &value);
    void setValue(const QByteArray &value);
    void setValue(const QDate &value);
    void setValue(const QTime &value);

    
    int getValueAsInt();
    unsigned int getValueAsUnsignedInt();
    float getValueAsFloat();
    double getValueAsDouble();
    QString getValueAsQString();
    QByteArray getValueAsByteArray();
    QDate getValueAsDate();
    QTime getValueAsTime();

    
    ValueRepresentation getValueRepresentation();

    
    void setValueRepresentation(ValueRepresentation value);

private:
    
    QVariant m_value;

    
    ValueRepresentation m_valueRepresentation;

};

}

#endif
