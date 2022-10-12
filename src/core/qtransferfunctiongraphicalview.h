#ifndef QTRANSFERFUNCTIONGRAPHICALVIEW_H
#define QTRANSFERFUNCTIONGRAPHICALVIEW_H

#include "qtransferfunctionview.h"
#include "ui_qtransferfunctiongraphicalviewbase.h"

namespace dview {

 
                                                
   
class QTransferFunctionGraphicalView : public QTransferFunctionView, private Ui::QTransferFunctionGraphicalViewBase {
Q_OBJECT

public:
    
    explicit QTransferFunctionGraphicalView(TransferFunctionEditor *editor, QWidget *parent = 0);

protected:
    
    virtual void makeConnections();

protected slots:
    
    virtual void setTransferFunction(const TransferFunction &transferFunction);

    
    virtual void setName(const QString &name);
    
    virtual void setColorTransferFunction(const ColorTransferFunction &colorTransferFunction);
    
    virtual void setScalarOpacityTransferFunction(const OpacityTransferFunction &scalarOpacityTransferFunction);



    
    virtual void addColorPoint(double x, const QColor &color);
    
    virtual void removeColorPoint(double x);

    
    virtual void addScalarOpacityPoint(double x, double opacity);
    
    virtual void removeScalarOpacityPoint(double x);






private:
    Q_DISABLE_COPY(QTransferFunctionGraphicalView)

    
    void enableEditingConnections();
    
    void disableEditingConnections();

private:
    
    bool m_editingConnectionsEnabled;

};

} 

#endif 
