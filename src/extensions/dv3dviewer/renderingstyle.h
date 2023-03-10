#ifndef DVIEWRENDERINGSTYLE_H
#define DVIEWRENDERINGSTYLE_H

#include "transferfunction.h"

namespace dview {

 
                                                          
   
class RenderingStyle {

public:

    
    enum Method { RayCasting, MIP, IsoSurface };

    
    Method getMethod() const;
    void setMethod(Method method);
    
    bool getShading() const;
    void setShading(bool shading);
    
    double getAmbientCoefficient() const;
    void setAmbientCoefficient(double ambientCoefficient);
    double getDiffuseCoefficient() const;
    void setDiffuseCoefficient(double diffuseCoefficient);
    double getSpecularCoefficient() const;
    void setSpecularCoefficient(double specularCoefficient);
    double getSpecularPower() const;
    void setSpecularPower(double specularPower);
    
    const TransferFunction& getTransferFunction() const;
    void setTransferFunction(const TransferFunction &transferFunction);
    
    double getIsoValue() const;
    void setIsoValue(double isoValue);

    
    QVariant toVariant() const;
    static RenderingStyle fromVariant(const QVariant &variant);

private:

    
    Method m_method;
    
    bool m_shading;
    
    double m_ambientCoefficient;
    double m_diffuseCoefficient;
    double m_specularCoefficient;
    double m_specularPower;
    
    TransferFunction m_transferFunction;
    
    double m_isoValue;

};

}

#endif
