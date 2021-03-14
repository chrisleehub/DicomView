#include "dicomvaluerepresentationconverter.h"

#include <QStringList>
#include <QLocale>
#include <QVector2D>

#include "mathtools.h"

namespace dview {


const QString DICOMValueRepresentationConverter::ValuesSeparator("\\");

DICOMValueRepresentationConverter::DICOMValueRepresentationConverter()
{
}

DICOMValueRepresentationConverter::~DICOMValueRepresentationConverter()
{
}

QVector<double> DICOMValueRepresentationConverter::decimalStringToDoubleVector(const QString &decimalString, bool *ok)
{



    


    QVector<double> result;
    QStringList valuesList = decimalString.split(ValuesSeparator);
    

    bool localOk;
    
    if (decimalString.isEmpty())
    {

        localOk = true;
    }
    else
    {
        QLocale cLocale(QLocale::C);
        double convertedValue;
        foreach (const QString &value, valuesList)
        {

            convertedValue = cLocale.toDouble(value, &localOk);
            if (localOk == false)
            {
                break;
            }
            else
            {
                result << convertedValue;
            }
        }
    }


    if (ok != 0)
    {
        *ok = localOk;
    }
    

    if (localOk == false)
    {
        return QVector<double>();
    }
    else
    {
        return result;
    }
}

QVector2D DICOMValueRepresentationConverter::decimalStringTo2DDoubleVector(const QString &decimalString, bool *ok)
{
    QVector<double> vectorValue = DICOMValueRepresentationConverter::decimalStringToDoubleVector(decimalString, ok);
    
    bool localOk = true;
    QVector2D vector2DValue(0, 0);
    

    if (ok != 0)
    {
        localOk = *ok;
    }
    

    if (localOk)
    {

        if (vectorValue.size() == 2)
        {
            vector2DValue.setX(vectorValue.at(0));
            vector2DValue.setY(vectorValue.at(1));
            localOk = true;
        }
        else
        {
            localOk = false;
        }
    }

    if (ok != 0)
    {
        *ok = localOk;
    }
        
    return vector2DValue;
}

QVector<uint> DICOMValueRepresentationConverter::unsignedLongStringToUintVector(const QString &unsignedLongString)
{

    if (unsignedLongString.isEmpty())
    {
        return QVector<uint>();
    }

    QVector<QStringRef> strings = unsignedLongString.splitRef(ValuesSeparator);
    QVector<uint> values(strings.size());

    for (int i = 0; i < strings.size(); i++)
    {
        values[i] = strings[i].toUInt();
    }

    return values;
}

QTime DICOMValueRepresentationConverter::timeToQTime(const QString &timeString)
{


    QStringList splittedTime = timeString.trimmed().split(".");
    QString simpleTime = splittedTime.first().trimmed();
    QTime time;
    switch (simpleTime.size())
    {
        case 2:

            time = QTime(simpleTime.toInt(), 0);
            break;

        case 4:

            time.setHMS(simpleTime.left(2).toInt(), simpleTime.right(2).toInt(), 0);
            break;

        case 6:
            {

                int seconds = simpleTime.right(2).toInt();
                if (seconds == 60)
                {

                    seconds = 59;
                }

                simpleTime.chop(2);
                int minutes = simpleTime.right(2).toInt();
            
                simpleTime.chop(2);
                int hours = simpleTime.toInt();
            
                time.setHMS(hours, minutes, seconds);
            }
            break;

        default:
            break;
    }

    if (time.isValid())
    {
        if (splittedTime.count() == 2)
        {

            int milliseconds = splittedTime.last().left(3).toInt();
            time = time.addMSecs(milliseconds);
        }
    }
    
    return time;
}

}
