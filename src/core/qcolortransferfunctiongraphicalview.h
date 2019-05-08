#ifndef QCOLORTRANSFERFUNCTIONGRAPHICALVIEW_H
#define QCOLORTRANSFERFUNCTIONGRAPHICALVIEW_H

#include <QGraphicsView>

namespace dview {

class ColorTransferFunction;

 
                                                         
   
class QColorTransferFunctionGraphicalView : public QGraphicsView {
Q_OBJECT

public:
    
    explicit QColorTransferFunctionGraphicalView(QWidget *parent = 0);

    
    void setColorTransferFunction(const ColorTransferFunction &colorTransferFunction);
    
    
    void requestBackgroundUpdate();
    

signals:
    
    void nodeAdded(double x, const QColor &color);
    
    void nodeRemoved(double x);
    
    void nodeMoved(double origin, double destination);
    
    void nodesMoved(const QList<double> &origins, double offset);
    
    void nodeChangedColor(double x, const QColor &color);

protected:
    
    
    virtual void mousePressEvent(QMouseEvent *event);
    virtual void mouseMoveEvent(QMouseEvent *event);
    virtual void mouseReleaseEvent(QMouseEvent *event);
    virtual void mouseDoubleClickEvent(QMouseEvent *event);
    virtual void wheelEvent(QWheelEvent *event);
    

private:
    Q_DISABLE_COPY(QColorTransferFunctionGraphicalView)

    
    void updateBackground();
    
    void addNode(double x);
    
    void removeNode(double x);
    
    void beginMoveNodes();
    
    void endMoveNodes();
    
    void changeNodeColor(double x);

private:
    
    double m_zoom;
    
    bool m_backgroundUpdateRequested;

};

} 

#endif 
