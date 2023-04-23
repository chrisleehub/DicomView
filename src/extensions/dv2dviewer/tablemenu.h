#ifndef DVIEWTABLEMENU_H
#define DVIEWTABLEMENU_H

#include <QWidget>


class QGridLayout;
class QLabel;
class QEvent;
class QMouseEvent;

namespace dview {


class ItemMenu;

 
                                                                                       
   
class TableMenu : public QWidget {
Q_OBJECT
public:
    TableMenu(QWidget *parent = 0);

    ~TableMenu();

    
    void initializeTable();

    
    void dropTable();

public slots:
    
    void verifySelected(ItemMenu *selected);

    
    void emitSelected(ItemMenu *selected);

signals:
    
    void selectedGrid(int, int);

protected:
    
    bool event(QEvent *event);

    
    void mouseMoveEvent (QMouseEvent *event);

private:
    
    void addColumn();

    
    void addRow();

private:
    
    int m_columns;

    
    int m_rows;

    
    QGridLayout *m_gridLayout;

    
    QLabel *m_information;

    
    QList<ItemMenu*> m_itemList;

};

}

#endif
