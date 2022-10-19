#ifndef DVIEWQCOLORSPINBOX_H
#define DVIEWQCOLORSPINBOX_H

#include <QSpinBox>

namespace dview {

 
                                                                               
                                                                                 

                                                                
   
class QColorSpinBox : public QSpinBox {
Q_OBJECT

public:
    
    QColorSpinBox(QWidget *parent = 0);
    virtual ~QColorSpinBox();

    
    const QColor& getColor() const;

public slots:
    
    void setColor(const QColor &color);

signals:
    
    void colorChanged(const QColor &color);

private slots:
    
    void setOpacity(int opacity);

private:
    
    QColor m_color;
    
    bool m_settingColor;

};

}

#endif
