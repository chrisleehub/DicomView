#ifndef DVIEWTRANSDIFFERENCETOOLDATA_H
#define DVIEWTRANSDIFFERENCETOOLDATA_H

#include "tooldata.h"
#include <QPair>
#include <QVector>

namespace dview {

class Q2DViewer;
class Volume;

 
                                                                         
   
class TransDifferenceToolData : public ToolData {
Q_OBJECT
public:
    TransDifferenceToolData();
    ~TransDifferenceToolData();

    
    void setInputVolume(Volume *input);

    
    Volume* getInputVolume()
    {
        return m_inputVolume;
    }

    
    void setDifferenceVolume(Volume *input);

    
    Volume* getDifferenceVolume()
    {
        return m_differenceVolume;
    }

    
    int getSliceTranslationX(int sl)
    {
        return m_sliceTranslations[sl].first;
    }

    
    void setSliceTranslationX(int sl, int trX)
    {
        m_sliceTranslations[sl].first = trX;
    }

    
    void increaseSliceTranslationX(int sl, int trX)
    {
        m_sliceTranslations[sl].first += trX;
    }

    
    int getSliceTranslationY(int sl)
    {
        return m_sliceTranslations[sl].second;
    }

    
    void setSliceTranslationY(int sl, int trY)
    {
        m_sliceTranslations[sl].second = trY;
    }

    
    void increaseSliceTranslationY(int sl, int trY)
    {
        m_sliceTranslations[sl].second += trY;
    }

    
    int getReferenceSlice()
    {
        return m_referenceSlice;
    }

    
    void setReferenceSlice(int sl)
    {
        m_referenceSlice = sl;
    }

    void setActualDisplacement(int dx, int dy)
    {
        emit actualDisplacement(dx, dy);
    }

    void setFinalDisplacement(int dx, int dy)
    {
        emit finalDisplacement(dx, dy);
    }

public slots:
signals:
    
    void actualDisplacement(int, int);

    
    void finalDisplacement(int, int);

private:
    
    QVector<QPair<int, int> > m_sliceTranslations;

    
    Volume *m_inputVolume;
    Volume *m_differenceVolume;

    int m_dx, m_dy;

    
    int m_referenceSlice;
};

}

#endif
