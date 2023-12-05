#ifndef DVIEWQTREEWITHSEPARATORLINE_H
#define DVIEWQTREEWITHSEPARATORLINE_H

#include <QTreeWidget>
#include <QColor>

namespace dview {

                                                                                                            
   
class QTreeWidgetWithSeparatorLine : public QTreeWidget {
Q_OBJECT

public:
    
    QTreeWidgetWithSeparatorLine(QWidget *parent = 0);

    
    
    void drawRow(QPainter* painter, const QStyleOptionViewItem &options, const QModelIndex &rowIndex) const;

    
    QColor getSepatorLineColor() const;
    void setSeparatorLineColor(const QColor &separatorLineColor);

private:
    QColor m_sepatorLineColor;
};

}

#endif
