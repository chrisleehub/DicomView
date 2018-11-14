#ifndef DVIEWCURSOR3DTOOLDATA_H
#define DVIEWCURSOR3DTOOLDATA_H

#include "tooldata.h"

namespace dview {

class ImagePlane;

 
                                                                     
   
class Cursor3DToolData : public ToolData {
Q_OBJECT
public:
    Cursor3DToolData(QObject *parent = 0);
    ~Cursor3DToolData();

    
    QString getFrameOfReferenceUID() const;

    
    QString getInstanceUID() const;

    
    ImagePlane* getImagePlane() const;

    
    double* getOriginPointPosition() const;

    
    void hideCursors();

signals:
    
    void turnOffCursor();

public slots:
    
    
    
    
    void setFrameOfReferenceUID(const QString &frameOfReference);

    
    
    void setInstanceUID(const QString &instanceUID);

    
    
    
    
    void setImagePlane(ImagePlane *imagePlane);

    
    
    
    void setOriginPointPosition(double position[3]);

private:
    
    QString m_frameOfReferenceUID;

    
    QString m_instanceUID;

    
    ImagePlane* m_referenceImagePlane;

    
    double* m_originPointPosition;

    
    bool m_isVisible;
};

}

#endif
