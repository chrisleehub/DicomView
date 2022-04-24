#ifndef DVIEWQTRANSFERFUNCTIONEDITORBYGRADIENT_H
#define DVIEWQTRANSFERFUNCTIONEDITORBYGRADIENT_H

#include "qtransferfunctioneditor.h"

#include <QLineEdit>
#include "transferfunction.h"

namespace dview {

class ShadeWidget;

 
                                                           

                                                                    
                                                                            
                                                                                 
                            

                                                                                 
                                                                               
                                       

                                                                
   
class QTransferFunctionEditorByGradient : public QTransferFunctionEditor {
Q_OBJECT

public:
    QTransferFunctionEditorByGradient(QWidget *parent = 0);
    virtual ~QTransferFunctionEditorByGradient();

    
    virtual void setTransferFunction(const TransferFunction &transferFunction);
    
    virtual const TransferFunction& getTransferFunction() const;

    void setGradientStops(const QGradientStops &stops);

public slots:
    void pointsUpdated();

signals:
    void gradientStopsChanged(const QGradientStops &stops);

private slots:
    void setTransferFunction(const QGradientStops &stops);
    void setTransferFunctionName(const QString &name);

private:
    QLineEdit *m_nameLineEdit;
    ShadeWidget *m_red_shade;
    ShadeWidget *m_green_shade;
    ShadeWidget *m_blue_shade;
    ShadeWidget *m_alpha_shade;

    
    TransferFunction m_transferFunction;

};

}

#endif
