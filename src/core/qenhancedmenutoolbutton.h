#ifndef QENHANCEDMENUTOOLBUTTON_H
#define QENHANCEDMENUTOOLBUTTON_H

#include <QToolButton>

namespace dview {

 
                                                                              

                                                                                                                                                           
                                                                                                                                                   
                                                                                                                                                  
                                                                                                                                                              
                                                                            

                                                                                                                                          
  
class QEnhancedMenuToolButton : public QToolButton {

    Q_OBJECT

public:
    
    enum MenuPosition { Above, Below };
    
    enum MenuAlignment { AlignLeft, AlignRight };

    
    QEnhancedMenuToolButton(QWidget *parent = 0);
    virtual ~QEnhancedMenuToolButton();

    
    
    
    QMenu* menu() const;
    
    
    
    void setMenu(QMenu *menu);

    
    void setMenuPosition(MenuPosition position);
    
    void setMenuAlignment(MenuAlignment alignment);

public slots:
    
    
    void showMenu();

private:
    
    Q_INVOKABLE void connectButtonToMenu();

private:
    
    
    QMenu *m_menu;

    
    MenuPosition m_menuPosition;
    
    MenuAlignment m_menuAlignment;

};

}

#endif
