#ifndef DVIEWINPUTOUTPUTSETTINGS_H
#define DVIEWINPUTOUTPUTSETTINGS_H

#include "defaultsettings.h"

namespace dview {

class InputOutputSettings : public DefaultSettings {
public:
    InputOutputSettings();
    ~InputOutputSettings();

    void init();

    
    
    static const QString DatabaseAbsoluteFilePath;
    
    static const QString CachePath;
    
    static const QString DeleteLeastRecentlyUsedStudiesInDaysCriteria;
    static const QString DeleteLeastRecentlyUsedStudiesNoFreeSpaceCriteria;
    static const QString MinimumGigaBytesToFreeIfCacheIsFull;
    static const QString MinimumFreeGigaBytesForCache;
    static const QString MinimumDaysUnusedToDeleteStudy;
    
    static const QString RetrievingStudy;

    
    static const QString RISRequestsPort;
    static const QString ListenToRISRequests;
    static const QString RISRequestViewOnceRetrieved;

    
    static const QString LastOpenedDICOMDIRPath;
    
    static const QString DICOMDIRStudyListColumnsWidth;
    static const QString CreateDICOMDIRStudyListColumnsWidth;
    static const QString CreateDICOMDIRGeometry;
    static const QString OperationStateColumnsWidth;
    static const QString PACSStudyListColumnsWidth;
    static const QString ConfigurationScreenPACSList;
    static const QString LocalDatabaseStudyList;
    static const QString LocalDatabaseSplitterState;
    static const QString QueryScreenGeometry;
    static const QString QueryScreenPACSListIsVisible;
    static const QString PACSStudyListSortByColumn;
    static const QString PACSStudyListSortOrder;
    static const QString LocalDatabaseStudyListSortByColumn;
    static const QString LocalDatabaseStudyListSortOrder;
    static const QString DICOMDIRStudyListSortByColumn;
    static const QString DICOMDIRStudyListSortOrder;

    
    static const QString LocalAETitle;
    static const QString IncomingDICOMConnectionsPort;
    static const QString PACSConnectionTimeout;
    static const QString MaximumPACSConnections;

    
    
    static const QString PacsListConfigurationSectionName;

    
    
    static const QString DICOMDIRBurningApplicationPathKey;
    
    static const QString DICOMDIRBurningApplicationParametersKey;
    
    static const QString DICOMDIRBurningApplicationCDParametersKey;
    
    static const QString DICOMDIRBurningApplicationDVDParametersKey;
    
    static const QString DICOMDIRBurningApplicationHasDifferentCDDVDParametersKey;
    
    static const QString ConvertDICOMDIRImagesToLittleEndianKey;
    
    static const QString DICOMDIRFolderPathToCopy;
    
    static const QString CopyFolderContentToDICOMDIROnCDOrDVD;
    
    static const QString CopyFolderContentToDICOMDIROnUSBOrHardDisk;

    
    static const QString InstitutionName;
    static const QString InstitutionTown;
    static const QString InstitutionAddress;
    static const QString InstitutionZipCode;
    static const QString InstitutionCountry;
    static const QString InstitutionPhoneNumber;
    static const QString InstitutionEmail;

    
    static const QString OperationStateListSortByColumn;
    static const QString OperationStateListSortOrder;

    
    static const QString SearchRelatedStudiesByName;
};

} 

#endif
