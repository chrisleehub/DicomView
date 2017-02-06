#ifndef DVIEW_DICOMFORMATTEDVALUESCONVERTER_H
#define DVIEW_DICOMFORMATTEDVALUESCONVERTER_H

#include <QList>
#include <QString>

namespace dview {

class PixelSpacing2D;
class VoiLut;
class WindowLevel;

  
                                                                                              
  
class DICOMFormattedValuesConverter {
public:
    DICOMFormattedValuesConverter();
    ~DICOMFormattedValuesConverter();

    
    
    
    
    
    
    static QList<WindowLevel> parseWindowLevelValues(const QString &windowWidthString, const QString &windowCenterString, const QString &explanationString = QString());

    
    static VoiLut parseVoiLut(const QString &lutDescriptor, const QString &lutExplanation, const QString &lutData);

    
    static PixelSpacing2D parsePixelSpacing(const QString &pixelSpacingString);

};

}

#endif
