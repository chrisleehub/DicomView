#include "qmrusortedtoolbuttonwithmenu.h"

#include <QMenu>

namespace dview {

QMruSortedToolButtonWithMenu::QMruSortedToolButtonWithMenu(QWidget *parent)
    : QToolButton(parent)
{
    setPopupMode(QToolButton::MenuButtonPopup);
    setMenu(new QMenu(this));
}

void QMruSortedToolButtonWithMenu::addAction(QAction *action)
{
    
    if (!action || hasAction(action))
    {
        return;
    }

    if (!defaultAction())
    {
        QToolButton::setDefaultAction(action);
    }
    else
    {
        menu()->addAction(action);
    }

    connect(action, &QAction::triggered, [=] { setDefaultAction(action); });
}

void QMruSortedToolButtonWithMenu::addActions(const QList<QAction *> &actions)
{
    foreach (QAction *action, actions)
    {
        addAction(action);
    }
}

QList<QAction*> QMruSortedToolButtonWithMenu::actions() const
{
    return !defaultAction() ? QList<QAction*>() : (QList<QAction*>() << defaultAction() << menu()->actions());
}

bool QMruSortedToolButtonWithMenu::hasAction(QAction *action) const
{
    return action && (defaultAction() == action || menu()->actions().contains(action));
}

void QMruSortedToolButtonWithMenu::setDefaultAction(QAction *action)
{
    if (!action)
    {
        return;
    }

    
    if (!hasAction(action))
    {
        addAction(action);
    }

    
    if (defaultAction() != action)
    {
        
        if (menu()->actions().isEmpty())
        {
            menu()->addAction(defaultAction());
        }
        else
        {
            menu()->insertAction(menu()->actions().first(), defaultAction());
        }

        
        if (menu()->actions().contains(action))
        {
            menu()->removeAction(action);
        }

        
        QToolButton::setDefaultAction(action);
    }
}

} 
