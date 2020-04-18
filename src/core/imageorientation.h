#ifndef UGDIMAGEORIENTATION_H
#define UGDIMAGEORIENTATION_H

#include <QString>
#include <QVector3D>

namespace dview {

 
                                                                                                                                                          
                                                                                              

                                                                                                                                                         

                                                                                        
   
class ImageOrientation {
public:
    ImageOrientation();
    ~ImageOrientation();
    
    
    ImageOrientation(const QVector3D &rowVector, const QVector3D &columnVector);
    
    
    
    bool setDICOMFormattedImageOrientation(const QString &imageOrientation);

    
    
    QString getDICOMFormattedImageOrientation() const;

    
    void setRowAndColumnVectors(const QVector3D &rowVector, const QVector3D &columnVector);
    
    
    
    QVector3D getRowVector() const;
    QVector3D getColumnVector() const;
    QVector3D getNormalVector() const;

    
    bool operator==(const ImageOrientation &imageOrientation) const;

private:
    
    QString convertToDICOMFormatString(const QVector3D &rowVector, const QVector3D &columnVector) const;

    
    void setVectorValuesToDefault();

private:
    
    
    
    QVector3D m_rowVector;
    QVector3D m_columnVector;
    QVector3D m_normalVector;
};

uint qHash(const ImageOrientation &imageOrientation);

} 

#endif
