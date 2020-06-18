#ifndef DVIEWIMAGEOVERLAYREADER_H
#define DVIEWIMAGEOVERLAYREADER_H

#include <QList>

#include "imageoverlay.h"

namespace gdcm {
class Image;
}

namespace dview {

class ImageOverlay;

 
                                                                                                                    
                                                                                                                                       
    
            
         
                              
                                               
               
     
                                    
     
            
  
class ImageOverlayReader {
public:
    ImageOverlayReader();
    ~ImageOverlayReader();

    
    void setFilename(const QString &filename);

    
    bool read();

    
    QList<ImageOverlay> getOverlays() const;

private:
    
    virtual gdcm::Image getGDCMImageFromFile(const QString &filename);

private:
    
    QString m_filename;

    
    QList<ImageOverlay> m_overlaysList;
};

}

#endif
