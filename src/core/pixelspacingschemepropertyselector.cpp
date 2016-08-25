#include "pixelspacingschemepropertyselector.h"

#include "image.h"
#include "series.h"

namespace dview {

PixelSpacingSchemePropertySelector::PixelSpacingSchemePropertySelector()
{
    m_estimatedRadiographicMagnificationFactor = 1.0;
}

PixelSpacingSchemePropertySelector::~PixelSpacingSchemePropertySelector()
{
}

void PixelSpacingSchemePropertySelector::initialize(const Image *image)
{
    if (image)
    {
        if (image->getParentSeries())
        {
            m_modality = image->getParentSeries()->getModality();
        }

        m_pixelSpacing = image->getPixelSpacing();
        m_imagerPixelSpacing = image->getImagerPixelSpacing();
        m_estimatedRadiographicMagnificationFactor = image->getEstimatedRadiographicMagnificationFactor();
    }

    m_pixelSpacingIsPresent = m_pixelSpacing.isValid();
    m_imagerPixelSpacingIsPresent = m_imagerPixelSpacing.isValid();
}

void PixelSpacingSchemePropertySelector::execute(const Image *image)
{
    initialize(image);
    
    if (m_pixelSpacingIsPresent && !m_imagerPixelSpacingIsPresent)
    {
        runPixelSpacingSelector();
    }
    else if (!m_pixelSpacingIsPresent && m_imagerPixelSpacingIsPresent)
    {
        
        if (m_modality == "MG" && m_estimatedRadiographicMagnificationFactor != 0.0 && m_estimatedRadiographicMagnificationFactor != 1.0)
        {
            
            runImagerPixelSpacingWithMagnificationFactorSelector();
        }
        else
        {
            
            runImagerPixelSpacingSelector();
        }
    }
    else if (m_pixelSpacingIsPresent && m_imagerPixelSpacingIsPresent)
    {
        
        if (m_pixelSpacing.isEqual(m_imagerPixelSpacing))
        {
            
            runEqualPixelSpacingAndImagerPixelSpacingSelector();
        }
        else
        {
            
            runDifferentPixelSpacingAndImagerPixelSpacingSelector();
        }
    }
    else if (!m_pixelSpacingIsPresent && !m_imagerPixelSpacingIsPresent)
    {
        
        runNoSpacingPresentSelector();
    }
}

} 
