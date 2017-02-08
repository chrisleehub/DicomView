#ifndef QCEABOUTCONTENT_H
#define QCEABOUTCONTENT_H

#include "ui_qceaboutcontentbase.h"

namespace dview {

class QCeAboutContent : public QWidget, private ::Ui::QCeAboutContentBase
{
    Q_OBJECT

public:
    explicit QCeAboutContent(QWidget *parent = nullptr);

};

} 

#endif 
