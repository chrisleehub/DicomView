#ifndef DVIEWSLICEHANDLER_H
#define DVIEWSLICEHANDLER_H

#include <QObject>

#include "orthogonalplane.h"

namespace dview {

class Volume;

 
                                                                                         
  
class SliceHandler : public QObject {
Q_OBJECT
public:
    SliceHandler(QObject *parent = 0);
    ~SliceHandler();

    void setVolume(Volume *volume);

    void setViewPlane(const OrthogonalPlane &viewPlane);
    const OrthogonalPlane& getViewPlane() const;

    void setSlice(int slice);
    int getCurrentSlice() const;

    
    int getMinimumSlice() const;
    
    int getMaximumSlice() const;
    
    
    int getNumberOfSlices() const;
    
    void setPhase(int phase);
    int getCurrentPhase() const;

    int getNumberOfPhases() const;
    
    void setSlabThickness(double thickness);
    double getSlabThickness() const;

    
    double getMaximumSlabThickness() const;

    
    int getNumberOfSlicesInSlabThickness() const;

    
    
    
    double getSliceThickness() const;

protected:
    virtual bool isLoopEnabledForSlices() const;
    virtual bool isLoopEnabledForPhases() const;

protected:
    int m_minSliceValue;
    int m_numberOfSlices;
    int m_numberOfPhases;

private:
    
    void reset();

    
    bool isValidSlabThickness(double thickness);

private:
    Volume *m_volume;
    OrthogonalPlane m_viewPlane;
    double m_slabThickness;
    int m_currentSlice;
    int m_currentPhase;

};

} 

#endif
