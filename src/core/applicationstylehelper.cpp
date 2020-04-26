#include "applicationstylehelper.h"
#include <QApplication>
#include <QFont>
#include "mathtools.h"

namespace dview {

double ApplicationStyleHelper::m_systemFontSize = 0;

ApplicationStyleHelper::ApplicationStyleHelper(bool applyScaleFactor)
{
    m_applyScaleFactor = applyScaleFactor;
}

int ApplicationStyleHelper::getScaledFontSize(double multiplier) const
{
    if (m_systemFontSize == 0) {
        m_systemFontSize = QApplication::font().pointSizeF();
    }

    double fontSize = m_systemFontSize;
    fontSize *= multiplier;
    if (m_applyScaleFactor)
    {
        fontSize *= ((QGuiApplication*)(QApplication::instance()))->devicePixelRatio();
    }
    return MathTools::roundToNearestInteger(fontSize);
}

int ApplicationStyleHelper::getToolsFontSize() const
{
    return getScaledFontSize(1.125);
}

int ApplicationStyleHelper::getCornerAnnotationFontSize() const
{
    return getScaledFontSize(1.125);
}

int ApplicationStyleHelper::getOrientationAnnotationFontSize() const
{
    return getScaledFontSize(1.25);
}

int ApplicationStyleHelper::getDefaultFontSize() const
{
    return getScaledFontSize(1);
}


} 
