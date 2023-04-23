#include "defaultmeasurementtypeselector.h"

namespace dview {

DefaultMeasurementTypeSelector::DefaultMeasurementTypeSelector()
 : PixelSpacingSchemePropertySelector()
{
    m_defaultMeasurementType = MeasurementManager::NoDefinedUnits;
}

DefaultMeasurementTypeSelector::~DefaultMeasurementTypeSelector()
{
}

MeasurementManager::MeasurementType DefaultMeasurementTypeSelector::getDefaultMeasurementType(const Image *image)
{
    execute(image);
    return m_defaultMeasurementType;
}

void DefaultMeasurementTypeSelector::runPixelSpacingSelector()
{
    

    
    
    
    if (m_modality == "CR" || m_modality == "DX" || m_modality == "RF" || m_modality == "XA" || m_modality == "MG" || m_modality == "IO"
        || m_modality == "OP" || m_modality == "XC" || m_modality == "ES")
    {
        m_defaultMeasurementType = MeasurementManager::UnknownMeaning;
    }
    else if (m_modality == "CT" || m_modality == "MR" || m_modality == "PT" || m_modality == "SC" || m_modality == "US" || m_modality == "NM")
    {
        
        m_defaultMeasurementType = MeasurementManager::Physical;
    }
}

void DefaultMeasurementTypeSelector::runImagerPixelSpacingWithMagnificationFactorSelector()
{
    
    m_defaultMeasurementType = MeasurementManager::Magnified;
}

void DefaultMeasurementTypeSelector::runImagerPixelSpacingSelector()
{
    
    m_defaultMeasurementType = MeasurementManager::Detector;
}

void DefaultMeasurementTypeSelector::runEqualPixelSpacingAndImagerPixelSpacingSelector()
{
    
    m_defaultMeasurementType = MeasurementManager::Detector;
}

void DefaultMeasurementTypeSelector::runDifferentPixelSpacingAndImagerPixelSpacingSelector()
{
    
    m_defaultMeasurementType = MeasurementManager::Calibrated;
}

void DefaultMeasurementTypeSelector::runNoSpacingPresentSelector()
{
    
    m_defaultMeasurementType = MeasurementManager::NoDefinedUnits;
}

} 
