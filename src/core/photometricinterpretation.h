#ifndef DVIEWPHOTOMETRICINTERPRETATION_H
#define DVIEWPHOTOMETRICINTERPRETATION_H

#include <QString>
#include <QMap>

namespace dview {

 
                                                                      
                                                                            
 
class PhotometricInterpretation {
public:
    PhotometricInterpretation();
    
    
    enum PhotometricType { Monochrome1, Monochrome2, RGB, Palette_Color, YBR_Full, YBR_Full_422, YBR_Partial_422, YBR_Partial_420, YBR_ICT, YBR_RCT, None };
    
    PhotometricInterpretation(PhotometricType value);
    PhotometricInterpretation(const QString &value);
    ~PhotometricInterpretation();

    
    void setValue(PhotometricType value);
    void setValue(const QString &value);
    
    
    PhotometricType getValue() const;
    
    
    bool isColor() const;

    
    QString getAsQString() const;

    
    bool operator==(const PhotometricInterpretation &value) const;
    bool operator==(const PhotometricType &value) const;
    bool operator!=(const PhotometricInterpretation &value) const;
    bool operator!=(const PhotometricType &value) const;

private:
    
    void init();

    
    PhotometricType getFromString(const QString &value) const;

private:
    
    PhotometricType m_value;
    
    
    QMap<PhotometricType, QString> m_typeStringMap;
};

} 
#endif
