#ifndef DVIEWCORESETTINGS_H
#define DVIEWCORESETTINGS_H

#include "defaultsettings.h"

namespace dview {

class CoreSettings : public DefaultSettings {
public:
    CoreSettings();
    ~CoreSettings();

    void init();

    
    static const QString ScreenShotToolFolder;
    static const QString ScreenShotToolFileExtension;
    static const QString ScreenShotToolFilename;
    static const QString LogViewerGeometry;
    static const QString UserHangingProtocolsPath;
    static const QString UserDICOMDumpDefaultTagsPath;
    static const QString UserCustomWindowLevelsPath;
    static const QString RegisterStatLogs;

    static const QString LanguageLocale;

    
    
    
    
    static const QString ForcedImageReaderLibrary;

    
    
    static const QString ForceITKImageReaderForSpecifiedModalities;
    static const QString ForceVTKImageReaderForSpecifiedModalities;

    
    static const QString LastReleaseNotesVersionShown;

    
    static const QString LastVersionChecked;
    static const QString LastVersionCheckedDate;

    
    static const QString CheckVersionInterval;

    
    static const QString NeverShowNewVersionReleaseNotes;

    
    static const QString DontCheckNewVersionsOnline;

    
    static const QString UpdateCheckUrlAdditionalParameters;

    
    static const QString MammographyAutoOrientationExceptions;

    
    static const QString AllowAsynchronousVolumeLoading;
    
    static const QString MaximumNumberOfVolumesLoadingConcurrently;

    
    
    
    static const QString MaximumNumberOfVisibleVoiLutComboItems;

    
    static const QString QDICOMDumpBrowserGeometry;

    
    
    static const QString DefaultPACSListToQuery;
    
    static const QString PacsListConfigurationSectionName;

    
    static const QString ExternalApplicationsConfigurationSectionName;

    
    static const QString EnableQ2DViewerSliceScrollLoop;
    static const QString EnableQ2DViewerPhaseScrollLoop;

    static const QString EnableQ2DViewerWheelVolumeScroll;
    static const QString EnableQ2DViewerMouseWraparound;

    
    static const QString EnableQ2DViewerReferenceLinesForMR;
    static const QString EnableQ2DViewerReferenceLinesForCT;

    
    static const QString ModalitiesWithZoomToolByDefault;

    
    static const QString MagnifyingGlassZoomFactor;

    
    static const QString EnableQ2DViewerAutomaticSynchronizationForMR;
    static const QString EnableQ2DViewerAutomaticSynchronizationForCT;

    
    static const QString ModalitiesToApplyHangingProtocolsAsFirstOption;
    
    static const QString StudyLayoutConfigList;

    
    static const QString ModalitiesWithPropagationEnabledByDefault;
    
    
    static const QString MeasurementDisplayVerbosity;

    
    static const QString SUVMeasurementNormalizationType;

    
    static const QString EnabledSyncActionsKey;

    
    static const QString DontForceMultiSampling;

    
    static const QString ScaleFactor;

    
    static const QString CrosshairInnerDiameter;
    
    static const QString CrosshairOuterDiameter;

    
    static const QString ShowViewersTextualInformation;

    
    static const QString ComparisonModeDivision;
    enum ComparisonModeDivisionType { CurrentLeftPriorRight, CurrentRightPriorLeft, CurrentTopPriorBottom, CurrentBottomPriorTop };
    static ComparisonModeDivisionType comparisonModeDivisionTypeFromString(const QString &string);
    static QString comparisonModeDivisionTypeToString(ComparisonModeDivisionType division);

};

} 

#endif
