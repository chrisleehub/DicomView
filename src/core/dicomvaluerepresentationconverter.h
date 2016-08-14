#ifndef DVIEWDICOMVALUEREPRESENTATIONCONVERTER_H
#define DVIEWDICOMVALUEREPRESENTATIONCONVERTER_H

#include <QString>
#include <QVector>
#include <QVector2D>
#include <QTime>

namespace dview {

 
                                                                                                       
                                                                                                                    
   
class DICOMValueRepresentationConverter {
public:
    DICOMValueRepresentationConverter();
    ~DICOMValueRepresentationConverter();

    
    static const QString ValuesSeparator;
    
    
    
    
    
    static QVector<double> decimalStringToDoubleVector(const QString &decimalString, bool *ok = 0);

    
    
    static QVector2D decimalStringTo2DDoubleVector(const QString &decimalString, bool *ok = 0);

    
    static QVector<uint> unsignedLongStringToUintVector(const QString &unsignedLongString);

    
    static QTime timeToQTime(const QString &timeString);
};

} 

#endif
