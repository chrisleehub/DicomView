#include "qenhancedmenutoolbutton.h"

#include <QMenu>

namespace dview {

namespace {


QPoint getAbovePosition(const QEnhancedMenuToolButton *button)
{
    return button->mapToGlobal(QPoint(0, -button->menu()->sizeHint().height()));
}


QPoint getBelowPosition(const QEnhancedMenuToolButton *button)
{
    return button->mapToGlobal(button->rect().bottomLeft());
}


void alignRight(QPoint &menuPoint, const QEnhancedMenuToolButton *button)
{
    menuPoint.rx() -= button->menu()->sizeHint().width() - button->width();
}

}

QEnhancedMenuToolButton::QEnhancedMenuToolButton(QWidget *parent)
 : QToolButton(parent), m_menu(0), m_menuPosition(Below), m_menuAlignment(AlignLeft)
{
    connectButtonToMenu();
}

QEnhancedMenuToolButton::~QEnhancedMenuToolButton()
{
}

QMenu* QEnhancedMenuToolButton::menu() const
{
    return m_menu;
}

void QEnhancedMenuToolButton::setMenu(QMenu *menu)
{
    m_menu = menu;
}

void QEnhancedMenuToolButton::setMenuPosition(MenuPosition position)
{
    m_menuPosition = position;
}

void QEnhancedMenuToolButton::setMenuAlignment(MenuAlignment alignment)
{
    m_menuAlignment = alignment;
}

void QEnhancedMenuToolButton::showMenu()
{
    if (!menu())
    {
        return;
    }

    this->setDown(true);
    QPoint menuPoint;

    switch (m_menuPosition)
    {
        case Above:
            menuPoint = getAbovePosition(this);
            break;

        default:
        case Below:
            menuPoint = getBelowPosition(this);
            break;
    }

    switch (m_menuAlignment)
    {
        default:
        case AlignLeft:
            break;

        case AlignRight:
            alignRight(menuPoint, this);
            break;
    }

    
    disconnect(this, SIGNAL(pressed()), this, SLOT(showMenu()));

    menu()->exec(menuPoint);
    this->setDown(false);

    
    QMetaObject::invokeMethod(this, "connectButtonToMenu", Qt::QueuedConnection);
}

void QEnhancedMenuToolButton::connectButtonToMenu()
{
    connect(this, SIGNAL(pressed()), SLOT(showMenu()));
}

}
