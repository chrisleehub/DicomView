#ifndef QOPACITYTRANSFERFUNCTIONGRAPHICALVIEW_H
#define QOPACITYTRANSFERFUNCTIONGRAPHICALVIEW_H

#include <QGraphicsView>

namespace dview {

class OpacityTransferFunction;
class QOpacityTransferFunctionGraphicalViewNode;

 
                                                           
   
class QOpacityTransferFunctionGraphicalView : public QGraphicsView {
Q_OBJECT

public:
    
    explicit QOpacityTransferFunctionGraphicalView(QWidget *parent = 0);

    
    void setOpacityTransferFunction(const OpacityTransferFunction &opacityTransferFunction);

signals:
    
    void nodeAdded(double x, double opacity);
    
    void nodeRemoved(double x);
    
    
    
    
    
    

protected:
    
    
    virtual void mousePressEvent(QMouseEvent *event);
    virtual void mouseMoveEvent(QMouseEvent *event);
    virtual void mouseReleaseEvent(QMouseEvent *event);
    
    virtual void wheelEvent(QWheelEvent *event);
    

private:
    
    enum State { Ready, Adding, Removing };

    Q_DISABLE_COPY(QOpacityTransferFunctionGraphicalView)

    void fitInView(const QRectF &rect);

    
    QOpacityTransferFunctionGraphicalViewNode* addNode(const QPoint &position);
    
    void removeNode(const QPoint &position);
    
    
    
    
    
    

private:
    
    State m_state;

    
    
    
    

};

} 

#endif 
