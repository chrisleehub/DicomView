#ifndef DVIEWTRANSFERFUNCTION_H
#define DVIEWTRANSFERFUNCTION_H

#include "colortransferfunction.h"
#include "opacitytransferfunction.h"

class vtkLookupTable;

namespace dview {

 
                                                                                                                                                       
                                                                                                           
                                                                                                                                                           
                                                                                                                                 
                                                                                                                                                     
                    
   
class TransferFunction {

public:
    
    TransferFunction();
    
    TransferFunction(vtkLookupTable *lookupTable);

    bool operator ==(const TransferFunction &transferFunction) const;

    
    const QString& name() const;
    
    void setName(const QString &name);

    
    
    
    QColor get(double x) const;
    
    QColor getColor(double x) const;
    
    
    double getOpacity(double x) const;
    
    double getScalarOpacity(double x) const;
    
    double getGradientOpacity(double y) const;
    
    double getOpacity(double x, double y) const;
    
    void set(double x, const QColor &color, double opacity);
    
    void set(double x, int red, int green, int blue, double opacity);
    
    void set(double x, double red, double green, double blue, double opacity);
    
    void set(double x, double y, const QColor &color, double scalarOpacity, double gradientOpacity);
    
    void set(double x, double y, int red, int green, int blue, double scalarOpacity, double gradientOpacity);
    
    void set(double x, double y, double red, double green, double blue, double scalarOpacity, double gradientOpacity);
    
    void setColor(double x, const QColor &color);
    
    void setColor(double x, int red, int green, int blue);
    
    void setColor(double x, double red, double green, double blue);
    
    
    void setOpacity(double x, double opacity);
    
    void setScalarOpacity(double x, double opacity);
    
    void setGradientOpacity(double y, double opacity);
    
    void unset(double x);
    
    void unsetColor(double x);
    
    
    void unsetOpacity(double x);
    
    void unsetScalarOpacity(double x);
    
    void unsetGradientOpacity(double y);
    
    void clear();
    
    void clearColor();
    
    
    void clearOpacity();
    
    void clearScalarOpacity();
    
    void clearGradientOpacity();
    
    bool isSetColor(double x) const;
    
    
    bool isSetOpacity(double x) const;
    
    bool isSetScalarOpacity(double x) const;
    
    bool isSetGradientOpacity(double y) const;

    
    
    bool isEmpty() const;

    
    const QList<double>& keys() const;
    
    QList<double> keys(double begin, double end) const;
    
    
    QList<double> keysNear(double x, double distance) const;
    
    QList<double> colorKeys() const;
    
    
    QList<double> opacityKeys() const;
    
    QList<double> scalarOpacityKeys() const;
    
    QList<double> gradientOpacityKeys() const;

    
    
    void trim(double x1, double x2);

    
    
    TransferFunction toNewRange(double oldX1, double oldX2, double newX1, double newX2) const;

    
    
    TransferFunction to01(double x1, double x2) const;
    
    
    TransferFunction simplify() const;
    
    
    
    TransferFunction normalize() const;

    
    const ColorTransferFunction& colorTransferFunction() const;
    
    void setColorTransferFunction(const ColorTransferFunction &colorTransferFunction);
    
    
    const OpacityTransferFunction& opacityTransferFunction() const;
    
    
    void setOpacityTransferFunction(const OpacityTransferFunction &opacityTransferFunction);
    
    const OpacityTransferFunction& scalarOpacityTransferFunction() const;
    
    void setScalarOpacityTransferFunction(const OpacityTransferFunction &scalarOpacityTransferFunction);
    
    const OpacityTransferFunction& gradientOpacityTransferFunction() const;
    
    void setGradientOpacityTransferFunction(const OpacityTransferFunction &gradientOpacityTransferFunction);

    
    ::vtkColorTransferFunction* vtkColorTransferFunction() const;
    
    
    vtkPiecewiseFunction* vtkOpacityTransferFunction() const;
    
    vtkPiecewiseFunction* vtkScalarOpacityTransferFunction() const;
    
    vtkPiecewiseFunction* vtkGradientOpacityTransferFunction() const;

    
    QString toString() const;

    
    QVariant toVariant() const;
    
    static TransferFunction fromVariant(const QVariant &variant);

    
    vtkLookupTable* toVtkLookupTable() const;

    
    friend QDataStream& operator <<(QDataStream &stream, const TransferFunction &transferFunction);
    
    friend QDataStream& operator >>(QDataStream &stream, TransferFunction &transferFunction);

private:
    
    void updateKeys() const;

private:
    
    ColorTransferFunction m_color;
    
    OpacityTransferFunction m_scalarOpacity;
    
    OpacityTransferFunction m_gradientOpacity;
    
    mutable QList<double> m_keys;
    
    mutable bool m_changed;

};

}

#endif
