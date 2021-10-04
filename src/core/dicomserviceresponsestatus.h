#ifndef DVIEWDICOMRESPONSESTATUS_H
#define DVIEWDICOMRESPONSESTATUS_H

#include <QString>
#include <QList>

#include "dicomtag.h"
#include "dicomvalueattribute.h"

namespace dview {

 
                                                                                                                                  
                                                                                         
  
class DICOMServiceResponseStatus {
public:
    DICOMServiceResponseStatus();
    ~DICOMServiceResponseStatus();
    
    
    
    static const unsigned int RefusedOutOfResources; 
    static const unsigned int RefusedOutOfResourcesUnableToCalculateNumberOfMatches; 
    static const unsigned int RefusedOutOfResourcesUnableToPerformSubOperations; 
    static const unsigned int RefusedMoveDestinationUnknown; 
    static const unsigned int IdentifierDoesNotMatchSOPClass; 
    static const unsigned int ErrorDataSetDoesNotMatchSOPClass; 
    static const unsigned int ErrorCannotUnderstand; 
    static const unsigned int UnableToProcess; 
    
    static const unsigned int TerminatedDueToCancelRequest; 
    
    static const unsigned int WarningSubOperationsCompleteOneOrMoreFailures; 
    static const unsigned int WarningCoercionOfDataElements; 
    static const unsigned int WarningDatasetDoesNotMatchSOPClass; 
    static const unsigned int WarningElementsDiscarded; 
    
    static const unsigned int Pending; 
    static const unsigned int PendingWarningUnsupportedOptionalKeys; 
    
    static const unsigned int Success; 
    
    
    enum ServiceStatusType { FailureStatus, CancelStatus, WarningStatus, SuccessStatus, PendingStatus, UnknownStatus };
    
    
    enum ServiceType { CFind, CMove, CGet, CStore, UnknownService };

    
    void setStatusCode(unsigned int code);
    unsigned int getStatusCode() const;

    
    void setServiceType(ServiceType service);
    ServiceType getServiceType() const;

    
    QString getStatusCodeAsString() const;
    
    
    ServiceStatusType getServiceStatus() const;

    
    QList<DICOMTag> getRelatedFields();
    
    
    void addRelatedFieldValue(DICOMValueAttribute *value);

    
    QString toString() const;

    
    void clear();

    
    void dumpLog();

private:
    
    QString getServiceTypeAsString() const;

private:
    
    unsigned int m_statusCode;
    
    
    ServiceType m_serviceType;

    
    QList<DICOMValueAttribute*> m_relatedFieldsValues;
};

} 

#endif
