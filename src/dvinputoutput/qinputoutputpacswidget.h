
#ifndef DVIEWQINPUTOUTPUTPACSWIDGET_H
#define DVIEWQINPUTOUTPUTPACSWIDGET_H

#include "ui_qinputoutputpacswidgetbase.h"

#include <QMenu>
#include <QHash>

#include "pacsdevice.h"
#include "pacsjob.h"


class QString;

namespace dview {


class DicomMask;
class Patient;
class StatsWatcher;
class Status;
class Study;
class QOperationStateScreen;
class QueryPacsJob;

 
                                                                       
   
class QInputOutputPacsWidget : public QWidget, private Ui::QInputOutputPacsWidgetBase {
Q_OBJECT
public:
    
    enum ActionsAfterRetrieve { None = 0, View = 1, Load = 2 };

    
    QInputOutputPacsWidget(QWidget *parent = 0);
    ~QInputOutputPacsWidget();

    
    void queryStudy(DicomMask queryMask, QList<PacsDevice> pacsToQuery);

    
    void clear();

    
    void retrieve(const PacsDevice &pacsDevice, ActionsAfterRetrieve actionAfterRetrieve, Study *studyToRetrieve, const QString &seriesInstanceUIDToRetrieve = "", const QString &sopInstanceUIDToRetrieve = "");

signals:
    
    void clearSearchTexts();

    
    void viewRetrievedStudy(QString studyInstanceUID);

    
    void loadRetrievedStudy(QString studyInstanceUID);

    
    
    void studyRetrieveStarted(QString studyInstanceUID);

    
    void studyRetrieveFailed(QString studyInstanceUID);

    
    void studyRetrieveFinished(QString studyInstanceUID);

    
    void studyRetrieveCancelled(QString studyInstanceUID);

private:
    
    void createConnections();

    
    void createContextMenuQStudyTreeWidget();

    
    
    bool AreValidQueryParameters(DicomMask *maskToQuery, QList<PacsDevice> pacsToQuery);

    
    DicomMask buildSeriesDicomMask(QString studyInstanceUID);

    
    DicomMask buildImageDicomMask(QString studyInstanceUID, QString seriesInstanceUID);

    
    void showQueryPACSJobResults(PACSJobPointer queryPACSJob);

    
    void showErrorQueringPACS(PACSJobPointer queryPACSJob);

    
    
    void enqueueQueryPACSJobToPACSManagerAndConnectSignals(PACSJobPointer queryPacsJob);

private slots:
    
    void requestedSeriesOfStudy(Study *study);

    
    void requestedImagesOfSeries(Series *series);

    
    void retrieveSelectedItemsFromQStudyTreeWidget();

    
    
    void retrieveAndViewSelectedItemsFromQStudyTreeWidget();

    
    
    
    
    
    
    void cancelCurrentQueriesToPACS();

    
    void retrieveDICOMFilesFromPACSJobStarted(PACSJobPointer pacsJob);

    
    void retrieveDICOMFilesFromPACSJobFinished(PACSJobPointer pacsJob);

    
    void retrieveDICOMFilesFromPACSJobCancelled(PACSJobPointer pacsJob);
    
    
    void queryPACSJobFinished(PACSJobPointer pacsJob);

    
    void queryPACSJobCancelled(PACSJobPointer pacsJob);

private:
    QMenu m_contextMenuQStudyTreeWidget;

    
    QHash<int, ActionsAfterRetrieve> m_actionsWhenRetrieveJobFinished;

    
    QHash<int, PACSJobPointer> m_queryPACSJobPendingExecuteOrExecuting;

    StatsWatcher *m_statsWatcher;

    
    void setQueryInProgress(bool queryInProgress);

    
    void retrieveSelectedItemsFromQStudyTreeWidget(ActionsAfterRetrieve _actionsAfterRetrieve);

};

};

#endif
