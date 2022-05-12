#ifndef DVIEWIMAGEOVERLAYREGIONFINDER_H
#define DVIEWIMAGEOVERLAYREGIONFINDER_H

#include <QList>

class QBitArray;
class QRect;

namespace dview {

class ImageOverlay;

 
                                                                                                                                               
  
class ImageOverlayRegionFinder {

public:

    ImageOverlayRegionFinder(const ImageOverlay &overlay);

    
    
    
    void findRegions(bool optimizeForPowersOf2);
    
    const QList<QRect>& regions() const;

protected:

    
    static int distanceBetweenRegions(const QRect &region1, const QRect &region2);

private:

    
    int getDataIndex(int row, int column) const;
    
    int getRowIndex(int i) const;
    
    int getColumnIndex(int i) const;

    
    QRect growRegion(int row, int column, QBitArray &mask);
    
    void fillMaskForRegion(QBitArray &mask, const QRect &region);
    
    void addPadding(QRect &region);
    
    void removePadding(QRect &region);
    
    
    void addRegion(QRect &region, bool optimizeForPowersOf2);

private:

    
    const ImageOverlay &m_overlay;
    
    QList<QRect> m_regions;

};

}

#endif 
