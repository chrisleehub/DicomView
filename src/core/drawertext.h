// note: reviewed
﻿#ifndef DVIEWDRAWERTEXT_H
#define DVIEWDRAWERTEXT_H

#include "drawerprimitive.h"

class vtkTextActor;

namespace dview {

 
                                   
   
class DrawerText : public DrawerPrimitive {
Q_OBJECT
public:
    DrawerText(QObject *parent = 0);
    ~DrawerText();

    vtkProp* getAsVtkProp();

    
    void setText(const QString &text);

    
    QString getText();

    
    void setAttachmentPoint(double point[3]);

    
    double* getAttachmentPoint();

    
    QString getFontFamily();

    
    void setFontFamily(const QString &family);

    
    void setFontSize(int size);

    
    int getFontSize();

    
    void boldOn();

    
    void boldOff();

    
    void bold(bool bold);

    
    bool isBold();

    
    void italicOn();

    
    void italicOff();

    
    void italic(bool italic);

    
    bool isItalic();

    
    void shadowOn();

    
    void shadowOff();

    
    void setShadow(bool shadow);

    
    bool hasShadow();

    
    void setHorizontalJustification(const QString &horizontalJustification);

    
    QString getHorizontalJustification();

    
    void setVerticalJustification(const QString &verticalJustification);

    
    QString getVerticalJustification();

    
    void scaledTextOn();

    
    void scaledTextOff();

    
    void scaledText(bool scaled);

    
    bool isTextScaled();

    
    double getDistanceToPoint(double *point3D, double closestPoint[3]);

    
    
    virtual void getBounds(double bounds[6]);

    
    void setBackgroundColor(QColor color);
    QColor getBackgroundColor() const;

    
    void setBackgroundOpacity(double opacity);
    double getBackgroundOpacity() const;

public slots:
    void update();

protected slots:
    void updateVtkProp();

private:
    
    void updateVtkActorProperties();

    
    bool isInside(const double *point3D);

private:
    
    QString m_text;

    
    QString m_horizontalJustification;

    
    QString m_verticalJustification;

    
    QString m_fontFamily;

    
    int m_fontSize;

    
    bool m_shadow;

    
    bool m_italic;

    
    bool m_bold;

    
    double m_height;

    
    double m_width;

    
    bool m_scaled;

    
    vtkTextActor *m_vtkActor;

    
    double m_attachPoint[3];

    
    QColor m_backgroundColor;

    
    double m_backgroundOpacity;
};

}

#endif
