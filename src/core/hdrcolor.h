#ifndef DVIEWHDRCOLOR_H
#define DVIEWHDRCOLOR_H

#include <QColor>

namespace dview {

 
                                                           
   
class HdrColor {

public:
    
    HdrColor();
    
    HdrColor(float r, float g, float b, float a = 1.0);
    
    HdrColor(const QColor &color);
    
    ~HdrColor();

    
    bool isBlack() const;
    
    bool isTransparent() const;
    
    HdrColor& multiplyColorBy(float f);
    
    HdrColor& clamp();

    
    HdrColor operator +(const HdrColor &c) const;
    
    HdrColor& operator +=(const HdrColor &c);
    
    HdrColor operator *(const HdrColor &c) const;
    
    HdrColor& operator *=(const HdrColor &c);
    
    HdrColor operator *(float f) const;
    
    HdrColor& operator *=(float f);

    
    friend HdrColor operator *(float f, const HdrColor &c);

    
    QString toString() const;

    float red, green, blue, alpha;

};

inline HdrColor::HdrColor()
{
    red = green = blue = alpha = 0.0;
}

inline HdrColor::HdrColor(float r, float g, float b, float a)
{
    red = r;
    green = g;
    blue = b;
    alpha = a;
}

inline HdrColor::HdrColor(const QColor &color)
{
    red = color.redF();
    green = color.greenF();
    blue = color.blueF();
    alpha = color.alphaF();
}

inline HdrColor::~HdrColor()
{
}

inline bool HdrColor::isBlack() const
{
    return red == 0.0 && green == 0.0 && blue == 0.0;
}

inline bool HdrColor::isTransparent() const
{
    return alpha == 0.0;
}

inline HdrColor& HdrColor::multiplyColorBy(float f)
{
    red *= f;
    green *= f;
    blue *= f;
    return *this;
}

inline HdrColor& HdrColor::clamp()
{
    red = qBound(0.0f, red, 1.0f);
    green = qBound(0.0f, green, 1.0f);
    blue = qBound(0.0f, blue, 1.0f);
    alpha = qBound(0.0f, alpha, 1.0f);
    return *this;
}

inline HdrColor HdrColor::operator +(const HdrColor &c) const
{
    return HdrColor(red + c.red, green + c.green, blue + c.blue, alpha + c.alpha);
}

inline HdrColor& HdrColor::operator +=(const HdrColor &c)
{
    red += c.red;
    green += c.green;
    blue += c.blue;
    alpha += c.alpha;
    return *this;
}

inline HdrColor HdrColor::operator *(const HdrColor &c) const
{
    return HdrColor(red * c.red, green * c.green, blue * c.blue, alpha * c.alpha);
}

inline HdrColor& HdrColor::operator *=(const HdrColor &c)
{
    red *= c.red;
    green *= c.green;
    blue *= c.blue;
    alpha *= c.alpha;
    return *this;
}

inline HdrColor HdrColor::operator *(float f) const
{
    return HdrColor(red * f, green * f, blue * f, alpha * f);
}

inline HdrColor& HdrColor::operator *=(float f)
{
    red *= f;
    green *= f;
    blue *= f;
    alpha *= f;
    return *this;
}

inline HdrColor operator *(float f, const HdrColor &c)
{
    return c * f;
}

inline QString HdrColor::toString() const
{
    return QString("(%1, %2, %3, %4)").arg(red).arg(green).arg(blue).arg(alpha);
}

}

#endif
