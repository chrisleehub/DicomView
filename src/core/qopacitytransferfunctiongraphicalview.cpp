#include "qopacitytransferfunctiongraphicalview.h"

#include "opacitytransferfunction.h"
#include "qopacitytransferfunctiongraphicalviewline.h"
#include "qopacitytransferfunctiongraphicalviewnode.h"

#include <cmath>
#include <typeinfo>

#include <QMouseEvent>
#include <QWheelEvent>
#include <QtConcurrentFilter>

namespace {


bool isNode(const QGraphicsItem *item)
{
    return typeid(*item) == typeid(dview::QOpacityTransferFunctionGraphicalViewNode);
}


bool lessThan(const QGraphicsItem *item1, const QGraphicsItem *item2)
{
    return item1->x() < item2->x();
}

} 

namespace dview {

QOpacityTransferFunctionGraphicalView::QOpacityTransferFunctionGraphicalView(QWidget *parent)
 : QGraphicsView(parent), m_state(Ready)
{
    setFrameShape(QFrame::NoFrame);
    setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOn);
    setRenderHint(QPainter::Antialiasing);

    setScene(new QGraphicsScene(this));
    scale(1.0, -1.0);
    QGraphicsView::fitInView(0.0, 0.0, 1.0, 1.0);
}

void QOpacityTransferFunctionGraphicalView::setOpacityTransferFunction(const OpacityTransferFunction &opacityTransferFunction)
{
    scene()->clear();

    QList<double> keys = opacityTransferFunction.keys();
    QRectF rect;
    bool first = true;
    QOpacityTransferFunctionGraphicalViewNode *previousNode = 0;

    foreach (double x, keys)
    {
        double opacity = opacityTransferFunction.get(x);
        QOpacityTransferFunctionGraphicalViewNode *node = new QOpacityTransferFunctionGraphicalViewNode();
        node->setX(x);
        node->setY(opacity);
        node->setToolTip(QString("(%1, %2)").arg(x).arg(opacity));
        scene()->addItem(node);

        if (previousNode)
        {
            QOpacityTransferFunctionGraphicalViewLine *line = new QOpacityTransferFunctionGraphicalViewLine();
            line->setLeftNode(previousNode);
            line->setRightNode(node);
            previousNode->setRightLine(line);
            node->setLeftLine(line);
            scene()->addItem(line);
        }

        if (first)
        {
            first = false;
            rect.setLeft(x);
            rect.setRight(x);
            rect.setTop(opacity);
            rect.setBottom(opacity);
        }
        else
        {
            if (x < rect.left())
            {
                rect.setLeft(x);
            }
            if (x > rect.right())
            {
                rect.setRight(x);
            }
            if (opacity < rect.top())
            {
                rect.setTop(opacity);
            }
            if (opacity > rect.bottom())
            {
                rect.setBottom(opacity);
            }
        }

        previousNode = node;
    }

    fitInView(rect);
}

void QOpacityTransferFunctionGraphicalView::mousePressEvent(QMouseEvent *event)
{
    QGraphicsView::mousePressEvent(event);

    if (m_state != Ready)
    {
        DEBUG_LOG(QString("Mouse press inesperat (estat %1)").arg(m_state));
        return;
    }

    if (event->button() == Qt::LeftButton)
    {
        
        if (scene()->selectedItems().isEmpty())
        {
            m_state = Adding;
            QOpacityTransferFunctionGraphicalViewNode *node = addNode(event->pos());
            
            
            
            
            
            
            QPoint position = mapFromScene(node->pos());
            QCursor::setPos(mapToGlobal(position));
            QMouseEvent mouseEvent(event->type(), position, event->button(), event->buttons(), event->modifiers());
            QGraphicsView::mousePressEvent(&mouseEvent);
        }
        else
        {
            
        }
    }
    else if (event->button() == Qt::RightButton)
    {
        m_state = Removing;
    }
}

void QOpacityTransferFunctionGraphicalView::mouseMoveEvent(QMouseEvent *event)
{
    QGraphicsView::mouseMoveEvent(event);
}

void QOpacityTransferFunctionGraphicalView::mouseReleaseEvent(QMouseEvent *event)
{
    QGraphicsView::mouseReleaseEvent(event);

    if (m_state == Adding)
    {
        QGraphicsItem *node = scene()->selectedItems().first();
        emit nodeAdded(node->x(), node->y());
        m_state = Ready;
    }
    else if (m_state == Removing)
    {
        removeNode(event->pos());
        m_state = Ready;
    }
}

void QOpacityTransferFunctionGraphicalView::wheelEvent(QWheelEvent *event)
{
    double scale = pow(2.0, event->delta() / 240.0);

    if (event->modifiers().testFlag(Qt::ShiftModifier))
    {
        
        this->scale(1.0, scale);
    }
    else
    {
        
        this->scale(scale, 1.0);
    }
}

void QOpacityTransferFunctionGraphicalView::fitInView(const QRectF &rect)
{
    QRectF sceneRect(rect.x() - 0.05 * rect.width(), rect.y() - 0.05 * rect.height(), 1.1 * rect.width(), 1.1 * rect.height());
    scene()->setSceneRect(sceneRect);

    
    QGraphicsView::fitInView(rect);
}

QOpacityTransferFunctionGraphicalViewNode* QOpacityTransferFunctionGraphicalView::addNode(const QPoint &position)
{
    QPointF scenePosition = mapToScene(position);
    
    QOpacityTransferFunctionGraphicalViewNode *node = new QOpacityTransferFunctionGraphicalViewNode();
    node->setPos(scenePosition);
    node->setToolTip(QString("(%1, %2").arg(scenePosition.x()).arg(scenePosition.y()));
    scene()->addItem(node);

    
    
    QList<QGraphicsItem*> items = this->items();
    
    QtConcurrent::blockingFilter(items, isNode);
    
    std::sort(items.begin(), items.end(), lessThan);
    
    QList<QGraphicsItem*>::const_iterator it = std::lower_bound(items.begin(), items.end(), node, lessThan);
    Q_ASSERT(it != items.end());
    Q_ASSERT(*it == node);
    
    QOpacityTransferFunctionGraphicalViewNode *leftNode = 0;
    
    QOpacityTransferFunctionGraphicalViewNode *rightNode = 0;
    
    if (it != items.begin())
    {
        leftNode = dynamic_cast<QOpacityTransferFunctionGraphicalViewNode*>(*(it - 1));
        Q_ASSERT(leftNode);
    }
    
    if (it + 1 != items.end())
    {
        rightNode = dynamic_cast<QOpacityTransferFunctionGraphicalViewNode*>(*(it + 1));
        Q_ASSERT(rightNode);
    }

    
    
    QOpacityTransferFunctionGraphicalViewLine *leftLine = 0;
    
    QOpacityTransferFunctionGraphicalViewLine *rightLine = 0;
    if (leftNode && rightNode)
    {
        
        Q_ASSERT(leftNode->rightLine());
        Q_ASSERT(leftNode->rightLine()->rightNode() == rightNode);
        Q_ASSERT(rightNode->leftLine());
        Q_ASSERT(rightNode->leftLine()->leftNode() == leftNode);
        leftLine = leftNode->rightLine();
        rightLine = new QOpacityTransferFunctionGraphicalViewLine();
        scene()->addItem(rightLine);
    }
    else if (leftNode)  
    {
        
        Q_ASSERT(!leftNode->rightLine());
        leftLine = new QOpacityTransferFunctionGraphicalViewLine();
        scene()->addItem(leftLine);
    }
    else if (rightNode) 
    {
        
        Q_ASSERT(!rightNode->leftLine());
        rightLine = new QOpacityTransferFunctionGraphicalViewLine();
        scene()->addItem(rightLine);
    }

    
    if (leftLine)
    {
        leftNode->setRightLine(leftLine);
        leftLine->setLeftNode(leftNode);
        leftLine->setRightNode(node);
        node->setLeftLine(leftLine);
    }
    if (rightLine)
    {
        node->setRightLine(rightLine);
        rightLine->setLeftNode(node);
        rightLine->setRightNode(rightNode);
        rightNode->setLeftLine(rightLine);
    }

    return node;
}

void QOpacityTransferFunctionGraphicalView::removeNode(const QPoint &position)
{
    
    
    QList<QGraphicsItem*> items = this->items(position);
    
    QtConcurrent::blockingFilter(items, isNode);
    if (items.isEmpty())
    {
        return;
    }
    
    QOpacityTransferFunctionGraphicalViewNode *node;
    if (items.size() == 1)
    {
        node = dynamic_cast<QOpacityTransferFunctionGraphicalViewNode*>(items.first());
    }
    else
    {
        
        std::sort(items.begin(), items.end(), lessThan);
        
        QOpacityTransferFunctionGraphicalViewNode *auxiliarNode = new QOpacityTransferFunctionGraphicalViewNode();
        auxiliarNode->setPos(mapToScene(position));
        
        QList<QGraphicsItem*>::const_iterator it = std::lower_bound(items.begin(), items.end(), auxiliarNode, lessThan);
        delete auxiliarNode;
        if (it == items.begin())
        {
            node = dynamic_cast<QOpacityTransferFunctionGraphicalViewNode*>(*it);
        }
        else if (it == items.end())
        {
            node = dynamic_cast<QOpacityTransferFunctionGraphicalViewNode*>(*(it - 1));
        }
        else
        {
            double x = mapToScene(position).x();
            if (qAbs(x - (*it)->x()) < qAbs(x - (*(it - 1))->x()))
            {
                node = dynamic_cast<QOpacityTransferFunctionGraphicalViewNode*>(*it);
            }
            else
            {
                node = dynamic_cast<QOpacityTransferFunctionGraphicalViewNode*>(*(it - 1));
            }
        }
    }

    
    if (node->leftLine() && node->rightLine())
    {
        
        node->leftLine()->setRightNode(node->rightLine()->rightNode());
        node->rightLine()->rightNode()->setLeftLine(node->leftLine());
        scene()->removeItem(node->rightLine());
        delete node->rightLine();
    }
    else if (node->leftLine())  
    {
        
        node->leftLine()->leftNode()->setRightLine(0);
        scene()->removeItem(node->leftLine());
        delete node->leftLine();
    }
    else if (node->rightLine()) 
    {
        
        node->rightLine()->rightNode()->setLeftLine(0);
        scene()->removeItem(node->rightLine());
        delete node->rightLine();
    }

    
    scene()->removeItem(node);
    emit nodeRemoved(node->x());
    delete node;
}

} 
