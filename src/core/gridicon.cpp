// note: reviewed
﻿#include "gridicon.h"

namespace dview {

GridIcon::GridIcon(QWidget *parent) : GridIcon(QString(), parent)
{
}

GridIcon::GridIcon(const QString &iconType, QWidget *parent) : QFrame(parent)
{
    setIconType(iconType);
    this->setFrameShape(QFrame::Shape::StyledPanel);
    this->setFrameShadow(QFrame::Shadow::Plain);
}

GridIcon::~GridIcon()
{

}

void GridIcon::setIconType(QString iconType)
{
    if (iconType.isEmpty())
    {
        iconType = "axial";
    }
    this->setStyleSheet(QString("image: url(:/images/icons/%1.svg);").arg(iconType));
}

}
