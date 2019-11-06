#include "preferredpixelspacingselector.h"

namespace dview {

PreferredPixelSpacingSelector::PreferredPixelSpacingSelector()
 : PixelSpacingSchemePropertySelector()
{
}

PreferredPixelSpacingSelector::~PreferredPixelSpacingSelector()
{
}

PixelSpacing2D PreferredPixelSpacingSelector::getPreferredPixelSpacing(const Image *image)
{
    execute(image);
    return m_preferredSpacing;
}

void PreferredPixelSpacingSelector::runPixelSpacingSelector()
{
    m_preferredSpacing = m_pixelSpacing;
}

void PreferredPixelSpacingSelector::runImagerPixelSpacingWithMagnificationFactorSelector()
{
    
    
    m_preferredSpacing.setX(m_imagerPixelSpacing.x() / m_estimatedRadiographicMagnificationFactor);
    m_preferredSpacing.setY(m_imagerPixelSpacing.y() / m_estimatedRadiographicMagnificationFactor);
}

void PreferredPixelSpacingSelector::runImagerPixelSpacingSelector()
{
    m_preferredSpacing = m_imagerPixelSpacing;
}

void PreferredPixelSpacingSelector::runEqualPixelSpacingAndImagerPixelSpacingSelector()
{
    
    m_preferredSpacing = m_pixelSpacing;
}

void PreferredPixelSpacingSelector::runDifferentPixelSpacingAndImagerPixelSpacingSelector()
{
    
    m_preferredSpacing = m_pixelSpacing;
}

void PreferredPixelSpacingSelector::runNoSpacingPresentSelector()
{
    
    
}

} 
