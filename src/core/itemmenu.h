#ifndef DVIEWITEMMENU_H
#define DVIEWITEMMENU_H

#include <QFrame>


class QVariant;
class QEvent;

namespace dview {

 
                                                                                                                                                               
                                                             
   
class ItemMenu : public QFrame {
Q_OBJECT
public:
    ItemMenu(QWidget *parent = 0);

    ~ItemMenu();

    
    void setData(QString data);

    
    QString getData();

    
    void setFixed(bool option);

    
    void setSelected(bool option);

    
    bool hasBorder() const;
    
    void setBorder(bool on);

signals:
    
    void isActive(ItemMenu *);

    
    void isSelected(ItemMenu *);

protected:
    
    bool event(QEvent *event);

protected:
    
    QString m_data;

    
    bool m_fixed;

    
    bool m_selected;

    
    bool m_border;

};

}

#endif
