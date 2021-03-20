#include "qscrollareawithbettersizehint.h"

#include <QScrollBar>

namespace dview {

QScrollAreaWithBetterSizeHint::QScrollAreaWithBetterSizeHint(QWidget *parent)
    : QScrollArea(parent)
{
}




QSize QScrollAreaWithBetterSizeHint::sizeHint() const
{
    if (this->sizeAdjustPolicy() == QAbstractScrollArea::AdjustIgnored)
    {
        return QSize(256, 192);
    }

    if (this->sizeAdjustPolicy() == QAbstractScrollArea::AdjustToContents)
    {
        const int f = 2 * this->frameWidth();
        const QSize frame(f, f);
        const bool vbarHidden = !this->verticalScrollBar()->isVisible() || this->verticalScrollBarPolicy() == Qt::ScrollBarAlwaysOff;
        const bool hbarHidden = !this->horizontalScrollBar()->isVisible() || this->horizontalScrollBarPolicy() == Qt::ScrollBarAlwaysOff;
        const QSize scrollbars(vbarHidden ? 0 : this->verticalScrollBar()->sizeHint().width(),
                               hbarHidden ? 0 : this->horizontalScrollBar()->sizeHint().height());
        QSize sizeHint = frame + scrollbars + viewportSizeHint();

        return sizeHint;
    }

    return QAbstractScrollArea::sizeHint();
}

void QScrollAreaWithBetterSizeHint::resizeEvent(QResizeEvent *event)
{
    QScrollArea::resizeEvent(event);
    updateGeometry();
}

} 
