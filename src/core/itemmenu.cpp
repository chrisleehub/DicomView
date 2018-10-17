#include "itemmenu.h"

#include <QEvent>

namespace dview {

namespace {


QString getStyleSheet(bool selected, bool border)
{
    if (!selected && !border)
    {
        return "";
    }

    QString styleSheet = "udg--ItemMenu { ";

    if (selected)
    {
        styleSheet += "background-color: #8055a0ff; ";
    }

    if (border)
    {
        styleSheet += "border: 1px solid #909090; ";
    }

    styleSheet += "}";

    return styleSheet;
}

}

ItemMenu::ItemMenu(QWidget *parent)
 : QFrame(parent), m_selected(false), m_border(false)
{
    m_fixed = false;
}

ItemMenu::~ItemMenu()
{
}

bool ItemMenu::event(QEvent *event)
{
    if (event->type() == QEvent::Enter)
    {
        setStyleSheet(getStyleSheet(true, m_border));
        emit isActive(this);
        return true;
    }
    else if (event->type() == QEvent::MouseButtonPress)
    {
        setStyleSheet(getStyleSheet(true, m_border));
        emit isSelected(this);
        return true;
    }
    else if (event->type() == QEvent::Leave && !m_fixed && !m_selected)
    {
        setStyleSheet(getStyleSheet(false, m_border));
        return true;
    }
    else
    {
        return QFrame::event(event);
    }
}

void ItemMenu::setFixed(bool option)
{
    m_fixed = option;
}

void ItemMenu::setSelected(bool option)
{
    m_selected = option;
    setStyleSheet(getStyleSheet(m_selected, m_border));
}

void ItemMenu::setData(QString data)
{
    m_data = data;
}

QString ItemMenu::getData()
{
    return m_data;
}

bool ItemMenu::hasBorder() const
{
    return m_border;
}

void ItemMenu::setBorder(bool on)
{
    m_border = on;
    setStyleSheet(getStyleSheet(m_selected, m_border));
}

}
