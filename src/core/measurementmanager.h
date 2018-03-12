#ifndef DVIEWMEASUREMENTMANAGER_H
#define DVIEWMEASUREMENTMANAGER_H

#include <QString>

namespace dview {

class Image;
class MeasureComputer;
 
                                                         
                                                                                         
                                                                                                       
 
class MeasurementManager {
public:

    enum MeasurementType { Detector, Magnified, Calibrated, Physical, NoDefinedUnits, UnknownMeaning };

    enum MeasurementUnitsType { Pixels, Millimetres, NotAvailable };

    
    
    
    
    
    enum MeasurementDisplayVerbosityType { Minimal, MinimalExplicit, Verbose, VerboseExplicit };
    
    
    static MeasurementDisplayVerbosityType getConfiguredDisplayVerbosity();

    
    static QString getMeasurementDisplayVerbosityTypeAsQString(MeasurementDisplayVerbosityType verbosity);
    
    
    static MeasurementUnitsType getMeasurementUnits(Image *image);
    static QString getMeasurementUnitsAsQString(Image *image);

    
    
    static QString getMeasurementForDisplay(MeasureComputer *measureComputer, Image *image, double dataSpacing[3], 
        MeasurementDisplayVerbosityType verbosity = Minimal);
    
    
    static MeasurementType getDefaultMeasurementType(Image *image);

private:
    
    static QString getMeasurementTypeInformationString(MeasurementType type);

    
    
    static QString getMeasurementForDisplayExplicit(MeasureComputer *measureComputer, Image *image, double dataSpacing[3], 
        MeasurementType explicitMeasurementType, bool verbose);
    
    
    
    
    static double computeMeasureExplicit(MeasureComputer *measureComputer, Image *image, double dataSpacing[3], MeasurementType explicitMeasurementType, 
        MeasurementType &appliedMeasurementType);
    
    
    
    static QString formatMeasurementForDisplay(double measurementValue, Image *image, MeasurementDisplayVerbosityType verbosity, int dimensions);
    
    
    static QString formatMeasurementForDisplayExplicit(double measurementValue, Image *image, MeasurementType explicitMeasurementType, bool verbose, int dimensions);

    
    static bool hasToAddDetectorMeasurementInformation(Image *image, MeasurementDisplayVerbosityType verbosity);

    
    static bool hasToBeExplicitAboutMeasurementType(MeasurementType measurementType, MeasurementDisplayVerbosityType verbosity);
};

} 

#endif
