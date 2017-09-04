#ifndef QOPACITYTRANSFERFUNCTIONGRAPHICALVIEWNODE_H
#define QOPACITYTRANSFERFUNCTIONGRAPHICALVIEWNODE_H

#include <QGraphicsEllipseItem>

namespace dview {

class QOpacityTransferFunctionGraphicalViewLine;

 
                                                                                                             
   
class QOpacityTransferFunctionGraphicalViewNode : public QGraphicsEllipseItem {

public:
    
    static const double Size;

    
    QOpacityTransferFunctionGraphicalViewNode();

    
    void storeOldX();
    
    double oldX() const;

    
    QOpacityTransferFunctionGraphicalViewLine* leftLine() const;
    
    void setLeftLine(QOpacityTransferFunctionGraphicalViewLine *leftLine);
    
    QOpacityTransferFunctionGraphicalViewLine* rightLine() const;
    
    void setRightLine(QOpacityTransferFunctionGraphicalViewLine *rightLine);

protected:
    
    virtual QVariant itemChange(GraphicsItemChange change, const QVariant &value);

private:
    
    static void fixLines(QOpacityTransferFunctionGraphicalViewNode *leftNode, QOpacityTransferFunctionGraphicalViewNode *rightNode);

private:
    
    double m_oldX;
    
    QOpacityTransferFunctionGraphicalViewLine *m_leftLine;
    
    QOpacityTransferFunctionGraphicalViewLine *m_rightLine;

};

} 

#endif 
