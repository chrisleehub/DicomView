#ifndef QUERYPACS
#define QUERYPACS

#include <QList>
#include <QHash>
#include <assoc.h>
#include <dcdeftag.h>

#include "pacsdevice.h"
#include "pacsrequeststatus.h"
#include "dicommask.h"
#include "dicomsource.h"
#include "dimsecservice.h"



class DcmDataset;

struct T_DIMSE_C_FindRQ;
struct T_DIMSE_C_FindRSP;

namespace dview {

class Patient;
class Study;
class Series;
class Image;
class DICOMTagReader;
class PACSConnection;

class QueryPacs : public DIMSECService {
public:
    
    QueryPacs(PacsDevice pacsDevice);
    ~QueryPacs();

    
    PACSRequestStatus::QueryRequestStatus query(const DicomMask &mask);

    
    
    
    
    void cancelQuery();

    
    QList<Patient*> getQueryResultsAsPatientStudyList();
    
    QList<Series*> getQueryResultsAsSeriesList();
    
    QList<Image*> getQueryResultsAsImageList();

private:
    
    PACSRequestStatus::QueryRequestStatus query();

    
    
    static void foundMatchCallback(void *callbackData, T_DIMSE_C_FindRQ *request, int responseCount, T_DIMSE_C_FindRSP *rsp, DcmDataset *responseIdentifiers);

    
    void cancelQuery(T_DIMSE_C_FindRQ *request);

    
    void addPatientStudy(DICOMTagReader *dicomTagReader);
    
    void addSeries(DICOMTagReader *dicomTagReader);
    
    void addImage(DICOMTagReader *dicomTagReader);

    
    PACSRequestStatus::QueryRequestStatus getDIMSEStatusCodeAsQueryRequestStatus(unsigned int dimseStatusCode);

private:
    T_ASC_PresentationContextID m_presId;
    DicomMask m_dicomMask;
    PacsDevice m_pacsDevice;
    PACSConnection *m_pacsConnection;

    QList<Patient*> m_patientStudyList;
    QList<Series*> m_seriesList;
    QList<Image*> m_imageList;

    
    bool m_cancelQuery;
    
    bool m_cancelRequestSent;

    
    DICOMSource m_resultsDICOMSource;

    
    bool m_patientStudyListGot;
    bool m_seriesListGot;
    bool m_imageListGot;
};
};
#endif
