#ifndef QCOLORTRANSFERFUNCTIONGRAPHICALVIEWNODE_H
#define QCOLORTRANSFERFUNCTIONGRAPHICALVIEWNODE_H

#include <QGraphicsRectItem>

namespace dview {

class QColorTransferFunctionGraphicalView;

 
                                                                                                         
   
class QColorTransferFunctionGraphicalViewNode : public QGraphicsRectItem {

public:
    
    QColorTransferFunctionGraphicalViewNode(QColorTransferFunctionGraphicalView *view);

    
    const QColor& color() const;
    
    void setColor(const QColor &color);
    
    void storeOldX();
    
    double oldX() const;

protected:
    
    virtual QVariant itemChange(GraphicsItemChange change, const QVariant &value);

private:
    
    QColorTransferFunctionGraphicalView *m_view;
    
    double m_oldX;
    
    QColor m_color;

};

} 

#endif 
