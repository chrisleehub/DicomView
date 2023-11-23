#ifndef DVIEW_QHANGINGPROTOCOLSGROUPWIDGET_H
#define DVIEW_QHANGINGPROTOCOLSGROUPWIDGET_H

#include <QWidget>
#include "ui_qhangingprotocolsgroupwidgetbase.h"

namespace dview {

class HangingProtocol;
class ItemMenu;

 
                                                                                                                                                                
  
class QHangingProtocolsGroupWidget : public QWidget, private Ui::QHangingProtocolsGroupWidgetBase
{
    Q_OBJECT
    Q_PROPERTY(QString caption READ getCaption WRITE setCaption)
    Q_PROPERTY(int numberOfColumns MEMBER m_numberOfColumns READ getNumberOfColumns WRITE setNumberOfColumns)

public:
    
    explicit QHangingProtocolsGroupWidget(QWidget *parent = 0);
    virtual ~QHangingProtocolsGroupWidget();

    
    QString getCaption() const;
    
    void setCaption(const QString &caption);

    
    int getNumberOfColumns() const;
    
    void setNumberOfColumns(int numberOfColumns);

    
    void setItems(const QList<HangingProtocol*> &hangingProtocols);

public slots:
    
    
    void setActiveItem(HangingProtocol *activeHangingProtocol);

signals:
    
    void selected(int id);

private:
    
    ItemMenu* createItem(const HangingProtocol *hangingProtocol);
    
    void clearItems();

private slots:
    
    void emitSelected(ItemMenu *selectedItem);

private:
    
    int m_numberOfColumns;

    
    QList<ItemMenu*> m_itemList;

};

} 

#endif 
