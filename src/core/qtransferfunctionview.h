#ifndef QTRANSFERFUNCTIONVIEW_H
#define QTRANSFERFUNCTIONVIEW_H

#include <QWidget>

namespace dview {

class ColorTransferFunction;
class OpacityTransferFunction;
class TransferFunction;
class TransferFunctionEditor;

 
                                                                    
   
class QTransferFunctionView : public QWidget {
Q_OBJECT

public:
    
    explicit QTransferFunctionView(TransferFunctionEditor *editor, QWidget *parent = 0);
    
    virtual ~QTransferFunctionView();

protected:
    
    virtual void makeConnections();

protected slots:
    
    virtual void setTransferFunction(const TransferFunction &transferFunction) = 0;

    
    virtual void setName(const QString &name) = 0;
    
    virtual void setColorTransferFunction(const ColorTransferFunction &colorTransferFunction) = 0;
    
    virtual void setScalarOpacityTransferFunction(const OpacityTransferFunction &scalarOpacityTransferFunction) = 0;



    
    virtual void addColorPoint(double x, const QColor &color) = 0;
    
    virtual void removeColorPoint(double x) = 0;

    
    virtual void addScalarOpacityPoint(double x, double opacity) = 0;
    
    virtual void removeScalarOpacityPoint(double x) = 0;






protected:
    
    TransferFunctionEditor *m_editor;

private:
    Q_DISABLE_COPY(QTransferFunctionView)

};

} 

#endif 
