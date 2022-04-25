#ifndef DVIEW_VOILUT_H
#define DVIEW_VOILUT_H

#include "transferfunction.h"
#include "windowlevel.h"

namespace dview {

 
                                                                                                                             
  
class VoiLut
{
public:
    
    VoiLut();
    
    VoiLut(const WindowLevel &windowLevel);
    
    VoiLut(const TransferFunction &lut);
    
    
    VoiLut(const TransferFunction &lut, const QString &originalExplanation);

    
    const WindowLevel& getWindowLevel() const;
    
    void setWindowLevel(const WindowLevel &windowLevel);

    
    const TransferFunction& getLut() const;
    
    
    void setLut(const TransferFunction &lut);

    
    const QString& getExplanation() const;
    
    void setExplanation(const QString &explanation);

    
    const QString& getOriginalLutExplanation() const;

    
    bool isWindowLevel() const;
    
    bool isLut() const;

    
    bool operator ==(const VoiLut &that) const;
    
    bool operator !=(const VoiLut &that) const;

    
    VoiLut inverse() const;

    
    vtkLookupTable* toVtkLookupTable() const;

private:
    
    WindowLevel m_windowLevel;
    
    TransferFunction m_lut;
    
    
    QString m_originalLutExplanation;

};

} 

#endif 
