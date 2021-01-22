#ifndef QOPACITYTRANSFERFUNCTIONGRAPHICALVIEWLINE_H
#define QOPACITYTRANSFERFUNCTIONGRAPHICALVIEWLINE_H

#include <QGraphicsLineItem>

namespace dview {

class QOpacityTransferFunctionGraphicalViewNode;

 
                                                              
   
class QOpacityTransferFunctionGraphicalViewLine : public QGraphicsLineItem {

public:
    
    QOpacityTransferFunctionGraphicalViewLine();

    
    QOpacityTransferFunctionGraphicalViewNode* leftNode() const;
    
    void setLeftNode(QOpacityTransferFunctionGraphicalViewNode *leftNode);
    
    QOpacityTransferFunctionGraphicalViewNode* rightNode() const;
    
    void setRightNode(QOpacityTransferFunctionGraphicalViewNode *rightNode);

    
    void update();

private:
    
    QOpacityTransferFunctionGraphicalViewNode *m_leftNode;
    
    QOpacityTransferFunctionGraphicalViewNode *m_rightNode;

};

} 

#endif 
