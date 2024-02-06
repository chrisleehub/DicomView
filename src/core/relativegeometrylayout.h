#ifndef DVIEW_RELATIVEGEOMETRYLAYOUT_H
#define DVIEW_RELATIVEGEOMETRYLAYOUT_H

#include <QLayout>

namespace dview {

 
                                                                                                                                                
  
                                                                                                         
  
class RelativeGeometryLayout : public QLayout
{
    Q_OBJECT
public:
    explicit RelativeGeometryLayout(QWidget *parent);
    explicit RelativeGeometryLayout();
    virtual ~RelativeGeometryLayout();

    
    void addItem(QLayoutItem *item, const QRectF &geometry);
    
    void addWidget(QWidget *widget, const QRectF &geometry);

    
    QRectF geometry(QLayoutItem *item) const;
    
    QRectF geometry(QWidget *widget) const;
    
    QRectF geometryAt(int index) const;

    
    void setGeometry(QLayoutItem *item, const QRectF &geometry);
    
    void setGeometry(QWidget *widget, const QRectF &geometry);
    
    void setGeometryAt(int index, const QRectF &geometry);

    
    virtual int count() const;

    
    virtual QLayoutItem* itemAt(int index) const;
    
    virtual QLayoutItem* takeAt(int index);

    
    virtual void setGeometry(const QRect &rect);

    
    virtual QSize sizeHint() const;

protected:
    
    virtual void addItem(QLayoutItem *item);

private:
    Q_DISABLE_COPY(RelativeGeometryLayout)

private:
    
    struct ItemWrapper
    {
        ItemWrapper(QLayoutItem *item, const QRectF &geometry) :
            item(item), geometry(geometry)
        {
        }

        QLayoutItem *item;
        QRectF geometry;
    };

    
    QList<ItemWrapper*> m_items;

};

} 

#endif 
