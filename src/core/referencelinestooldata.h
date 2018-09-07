#ifndef DVIEWREFERENCELINESTOOLDATA_H
#define DVIEWREFERENCELINESTOOLDATA_H

#include "tooldata.h"

namespace dview {

class ImagePlane;

 
                                                    
   
class ReferenceLinesToolData : public ToolData {
Q_OBJECT
public:
    ReferenceLinesToolData(QObject *parent = 0);
    ~ReferenceLinesToolData();

    
    
    QString getFrameOfReferenceUID() const;

    
    
    QList<ImagePlane*> getPlanesToProject() const;

public slots:
    
    
    
    
    void setFrameOfReferenceUID(const QString &frameOfReference);

    
    
    void setPlanesToProject(QList<ImagePlane*> planes);
    void setPlanesToProject(ImagePlane *plane);

private:
    
    QString m_frameOfReferenceUID;

    
    QList<ImagePlane*> m_planesToProject;
};

}

#endif
