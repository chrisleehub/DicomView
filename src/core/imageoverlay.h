#ifndef DVIEWIMAGEOVERLAY_H
#define DVIEWIMAGEOVERLAY_H

#include <QString>
#include <QSharedPointer>

class QRect;

namespace gdcm {
class Overlay;
}

namespace dview {

class DrawerBitmap;

 
                                                     
                                                               
  
class ImageOverlay {
public:
    ImageOverlay();
    ~ImageOverlay();

    
    void setRows(int rows);
    void setColumns(int columns);
    int getRows() const;
    int getColumns() const;

    
    void setOrigin(int x, int y);
    int getXOrigin() const;
    int getYOrigin() const;

    
    void setData(unsigned char *data);
    unsigned char* getData() const;

    
    bool isValid() const;

    
    
    ImageOverlay createSubOverlay(const QRect &region) const;

    
    
    QList<ImageOverlay> split() const;

    
    bool operator ==(const ImageOverlay &overlay) const;

    
    static ImageOverlay fromGDCMOverlay(const gdcm::Overlay &gdcmOverlay);

    
    
    
    
    
    
    static ImageOverlay mergeOverlays(const QList<ImageOverlay> &overlaysList, bool &ok);

    
    DrawerBitmap* getAsDrawerBitmap(double origin[3], double spacing[3]) const;

private:
    
    
    
    
    static void deleteDataArray(unsigned char dataArray[]);

    
    unsigned char* copyDataForSubOverlay(const QRect &region) const;

private:
    
    int m_rows, m_columns;

    
    
    
    
    
    int m_origin[2];

    
    QSharedPointer<unsigned char> m_data;
};

}

#endif
