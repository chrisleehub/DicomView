#include "decaycorrectionfactorformulacalculator.h"

#include <QTime>

#include "dicomtagreader.h"
#include "dicomsequenceattribute.h"
#include "dicomvalueattribute.h"
#include "dicomsequenceitem.h"
#include "dicomvaluerepresentationconverter.h"

namespace dview {

DecayCorrectionFactorFormulaCalculator::DecayCorrectionFactorFormulaCalculator()
{
    initializeParameters();
}

DecayCorrectionFactorFormulaCalculator::~DecayCorrectionFactorFormulaCalculator()
{
}

bool DecayCorrectionFactorFormulaCalculator::canCompute()
{
    gatherRequiredParameters();
    return parameterValuesAreValid();
}

double DecayCorrectionFactorFormulaCalculator::compute()
{
    gatherRequiredParameters();

    return DecayCorrectionFactorFormula::compute(m_radionuclideHalfLifeInSeconds, computeTimeLapseInSeconds());
}

void DecayCorrectionFactorFormulaCalculator::initializeParameters()
{
    m_radionuclideHalfLifeInSeconds = 0.0;
    m_timeLapseInSeconds = 0;
}

bool DecayCorrectionFactorFormulaCalculator::parameterValuesAreValid() const
{
    if (m_decayCorrection == "START" || m_decayCorrection == "ADMIN")
    {
        if (m_radionuclideHalfLifeInSeconds >= 0.0 && computeTimeLapseInSeconds() >= 0)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
    else if (m_decayCorrection == "NONE")
    {
        
        return false;
    }
    else
    {
        return false;
    }
}

void DecayCorrectionFactorFormulaCalculator::gatherRequiredParameters()
{
    
    gatherRequiredParameters(m_tagReaderSource);
}

void DecayCorrectionFactorFormulaCalculator::gatherRequiredParameters(DICOMTagReader *tagReader)
{
    if (!tagReader)
    {
        return;
    }

    m_decayCorrection = tagReader->getValueAttributeAsQString(DICOMDecayCorrection);

    QDateTime seriesDateTime;
    
    
    seriesDateTime.setTime(DICOMValueRepresentationConverter::timeToQTime(tagReader->getValueAttributeAsQString(DICOMSeriesTime)));
    if (seriesDateTime.time().isValid())
    {
        seriesDateTime.setDate(QDate::fromString(tagReader->getValueAttributeAsQString(DICOMSeriesDate), "yyyyMMdd"));
    }

    QDateTime radiopharmaceuticalStartDateTime;
    DICOMSequenceAttribute *radiopharmaceuticalInfoSequence = tagReader->getSequenceAttribute(DICOMRadiopharmaceuticalInformationSequence);
    if (radiopharmaceuticalInfoSequence)
    {
        if (!radiopharmaceuticalInfoSequence->getItems().isEmpty())
        {
            
            DICOMSequenceItem *item = radiopharmaceuticalInfoSequence->getItems().first();
            DICOMValueAttribute *radioPharmaceuticalStartDateTimeAttribute = item->getValueAttribute(DICOMRadiopharmaceuticalStartDateTime);
            if (radioPharmaceuticalStartDateTimeAttribute)
            {
                QString radioPharmaceuticalStartDateTimeString = radioPharmaceuticalStartDateTimeAttribute->getValueAsQString();
                radiopharmaceuticalStartDateTime.setTime(DICOMValueRepresentationConverter::timeToQTime(radioPharmaceuticalStartDateTimeString.mid(8)));
                if (radiopharmaceuticalStartDateTime.time().isValid())
                {
                    radiopharmaceuticalStartDateTime.setDate(QDate::fromString(radioPharmaceuticalStartDateTimeString.left(8), "yyyyMMdd"));
                }
            }
            else
            {
                DICOMValueAttribute *radioPharmaceuticalStartTime = item->getValueAttribute(DICOMRadiopharmaceuticalStartTime);
                if (radioPharmaceuticalStartTime)
                {
                    radiopharmaceuticalStartDateTime.setTime(DICOMValueRepresentationConverter::timeToQTime(radioPharmaceuticalStartTime->getValueAsQString()));
                    if (radiopharmaceuticalStartDateTime.time().isValid())
                    {
                        radiopharmaceuticalStartDateTime.setDate(seriesDateTime.date());
                    }
                }
            }
            m_radionuclideHalfLifeInSeconds = item->getValueAttribute(DICOMRadionuclideHalfLife)->getValueAsDouble();
        }
    }

    if (seriesDateTime.isValid() && radiopharmaceuticalStartDateTime.isValid())
    {
        int hoursInMsecs = radiopharmaceuticalStartDateTime.time().msecsTo(seriesDateTime.time());
        int daysInSecs = radiopharmaceuticalStartDateTime.date().daysTo(seriesDateTime.date()) * 86400;
        m_timeLapseInSeconds = daysInSecs + hoursInMsecs * 0.001;
    }
    else
    {
        m_timeLapseInSeconds = -1;
    }
}

double DecayCorrectionFactorFormulaCalculator::computeTimeLapseInSeconds() const
{
    if (m_decayCorrection == "ADMIN")
    {
        return 0.0;
    }
    else if (m_decayCorrection == "START")
    {
        return m_timeLapseInSeconds;
    }
    else
    {
        return -1.0;
    }
}

} 
