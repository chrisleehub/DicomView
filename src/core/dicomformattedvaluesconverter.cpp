#include "dicomformattedvaluesconverter.h"

#include "dicomvaluerepresentationconverter.h"
#include "logging.h"
#include "mathtools.h"
#include "pixelspacing2d.h"
#include "voilut.h"

#include <QColor>
#include <QRegularExpression>

namespace {


int getBase(const QString &data)
{
    if (data.contains(QRegularExpression("[a-f]", QRegularExpression::CaseInsensitiveOption)))
    {
        return 16;
    }
    else
    {
        return 10;
    }
}


QList<int> getValues(const QString &lutData)
{
    QStringList lutStringValues = lutData.split("\\");
    int base = getBase(lutData);
    QList<int> lutValues;

    foreach (const QString &stringValue, lutStringValues)
    {
        bool ok;
        int value = stringValue.toInt(&ok, base);
        lutValues.append(value);

        if (!ok)
        {
            DEBUG_LOG(QString("Error while parsing %1 as an int in base %2. Result: %3").arg(stringValue).arg(base).arg(value));
            WARN_LOG(QString("Error while parsing %1 as an int in base %2. Result: %3").arg(stringValue).arg(base).arg(value));
        }
    }

    return lutValues;
}


int getMaximum(const QList<int> &values)
{
    int maximum = 0;

    foreach (int value, values)
    {
        maximum = qMax(value, maximum);
    }

    return maximum;
}

}

namespace dview {

DICOMFormattedValuesConverter::DICOMFormattedValuesConverter()
{
}

DICOMFormattedValuesConverter::~DICOMFormattedValuesConverter()
{
}

QList<WindowLevel> DICOMFormattedValuesConverter::parseWindowLevelValues(const QString &windowWidthString, const QString &windowCenterString,
    const QString &explanationString)
{
    QList<WindowLevel> windowLevelList;



    bool ok;
    QVector<double> windowWidthArray = DICOMValueRepresentationConverter::decimalStringToDoubleVector(windowWidthString, &ok);
    if (!ok)
    {
        return windowLevelList;
    }
    
    QVector<double> windowCenterArray = DICOMValueRepresentationConverter::decimalStringToDoubleVector(windowCenterString, &ok);
    if (!ok)
    {
        return windowLevelList;
    }


    int maximumNumberOfWindowLevels = windowWidthArray.size() < windowCenterArray.size() ? windowWidthArray.size(): windowCenterArray.size();


    QStringList explanationsList = explanationString.split(DICOMValueRepresentationConverter::ValuesSeparator);
    
    for (int i = 0; i < maximumNumberOfWindowLevels; ++i)
    {
        WindowLevel newWindowLevel;

        newWindowLevel.setWidth(windowWidthArray.at(i));
        newWindowLevel.setCenter(windowCenterArray.at(i));

        if (i < explanationsList.count())
        {
            newWindowLevel.setName(explanationsList.at(i));
        }

        windowLevelList << newWindowLevel;
    }
    
    return windowLevelList;
}

VoiLut DICOMFormattedValuesConverter::parseVoiLut(const QString &lutDescriptor, const QString &lutExplanation, const QString &lutData)
{
    TransferFunction lut;
    lut.setName(lutExplanation);

    QList<int> lutValues = getValues(lutData);
    int dataMaximum = getMaximum(lutValues);

    double lutMaximum = MathTools::roundUpToPowerOf2(dataMaximum) - 1;
    int firstValueMapped = lutDescriptor.split("\\").at(1).toInt();
    int inputValue = firstValueMapped;

    foreach (int value, lutValues)
    {
        double outputValue = value / lutMaximum;
        lut.setColor(inputValue, outputValue, outputValue, outputValue);
        inputValue++;
    }

    lut = lut.simplify();


    lut.setColor(0.0, lut.getColor(firstValueMapped));
    lut.setColor(lutMaximum, lut.getColor(inputValue - 1));
    lut.setOpacity(0.0, 1.0);

    return lut;
}

PixelSpacing2D DICOMFormattedValuesConverter::parsePixelSpacing(const QString &pixelSpacingString)
{
    QStringList values = pixelSpacingString.split(DICOMValueRepresentationConverter::ValuesSeparator);

    if (values.size() == 2)
    {

        double rowSpacing = values.at(0).toDouble();
        double columnSpacing = values.at(1).toDouble();
        return PixelSpacing2D(columnSpacing, rowSpacing);
    }
    else
    {
        return PixelSpacing2D();
    }
}

}
