#ifndef TRANSFERFUNCTIONEDITOR_H
#define TRANSFERFUNCTIONEDITOR_H

#include <QObject>

#include "transferfunction.h"

#include <QPair>

class QUndoStack;

namespace dview {

 
                                                                                                                                                            
                                                                                                                       
                                                                      
   
class TransferFunctionEditor : public QObject {
Q_OBJECT

public:
    
    explicit TransferFunctionEditor(QObject *parent = 0);

    
    const TransferFunction& transferFunction() const;

    
    
    QUndoStack* undoStack() const;

public slots:
    
    void setTransferFunction(const TransferFunction &transferFunction);

    
    void setName(const QString &name);
    
    void setColorTransferFunction(const ColorTransferFunction &colorTransferFunction);
    
    void setScalarOpacityTransferFunction(const OpacityTransferFunction &scalarOpacityTransferFunction);
    
    void setGradientOpacityTransferFunction(const OpacityTransferFunction &gradientOpacityTransferFunction);

    
    void addColorPoint(double x, const QColor &color);
    
    void removeColorPoint(double x);
    
    void moveColorPoint(double origin, double destination);
    
    void moveColorPoints(const QList<double> &origins, double offset);
    
    void changeColorPoint(double x, const QColor &color);

    
    void addScalarOpacityPoint(double x, double opacity);
    
    void removeScalarOpacityPoint(double x);
    
    
    void moveScalarOpacityPoint(double origin, double destination);
    
    void changeScalarOpacityPoint(double x, double opacity);
    
    void moveAndChangeScalarOpacityPoints(const QList< QPair< double, QPair<double, double> > > &moves);

    
    void addGradientOpacityPoint(double y, double opacity);
    
    void removeGradientOpacityPoint(double y);
    
    
    void moveGradientOpacityPoint(double origin, double destination);
    
    void changeGradientOpacityPoint(double y, double opacity);
    
    void moveAndChangeGradientOpacityPoints(const QList< QPair< double, QPair<double, double> > > &moves);

    
    void redo();
    
    void undo();

signals:
    
    void transferFunctionChanged(const TransferFunction &transferFunction);

    
    void nameChanged(const QString &name);
    
    void colorTransferFunctionChanged(const ColorTransferFunction &colorTransferFunction);
    
    void scalarOpacityTransferFunctionChanged(const OpacityTransferFunction &scalarOpacityTransferFunction);
    
    void gradientOpacityTransferFunctionChanged(const OpacityTransferFunction &gradientOpacityTransferFunction);

    
    void colorPointAdded(double x, const QColor &color);
    
    void colorPointRemoved(double x);

    
    void scalarOpacityPointAdded(double x, double opacity);
    
    void scalarOpacityPointRemoved(double x);

    
    void gradientOpacityPointAdded(double y, double opacity);
    
    void gradientOpacityPointRemoved(double y);

private:
    
    
    class SetTransferFunctionCommand;
    class SetNameCommand;
    class SetColorTransferFunctionCommand;
    class SetScalarOpacityTransferFunctionCommand;
    class SetGradientOpacityTransferFunctionCommand;
    class AddColorPointCommand;
    class RemoveColorPointCommand;
    class AddScalarOpacityPointCommand;
    class RemoveScalarOpacityPointCommand;
    class AddGradientOpacityPointCommand;
    class RemoveGradientOpacityPointCommand;
    

    Q_DISABLE_COPY(TransferFunctionEditor)

    
    
    void setTransferFunctionCommand(const TransferFunction &transferFunction);
    void setNameCommand(const QString &name);
    void setColorTransferFunctionCommand(const ColorTransferFunction &colorTransferFunction);
    void setScalarOpacityTransferFunctionCommand(const OpacityTransferFunction &scalarOpacityTransferFunction);
    void setGradientOpacityTransferFunctionCommand(const OpacityTransferFunction &gradientOpacityTransferFunction);
    void addColorPointCommand(double x, const QColor &color);
    void removeColorPointCommand(double x);
    void addScalarOpacityPointCommand(double x, double opacity);
    void removeScalarOpacityPointCommand(double x);
    void addGradientOpacityPointCommand(double y, double opacity);
    void removeGradientOpacityPointCommand(double y);
    

private:
    
    TransferFunction m_transferFunction;
    
    QUndoStack *m_undoStack;

};

} 

#endif 
