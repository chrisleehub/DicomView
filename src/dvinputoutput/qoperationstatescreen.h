#ifndef DVIEWQOPERATIONSTATESCREEN_H
#define DVIEWQOPERATIONSTATESCREEN_H

#include "ui_qoperationstatescreenbase.h"

#include <QHash>

#include "pacsjob.h"


class QString;

namespace dview {


class Status;
class Operation;
class RetrieveDICOMFilesFromPACSJob;
class SendDICOMFilesToPACSJob;
class Study;


class QOperationStateScreen : public QDialog, private Ui::QOperationStateScreenBase {
Q_OBJECT
public:
    enum ColumnIndex { Status = 0, Direction = 1, FromTo = 2, PatientID = 3, PatientName = 4, Date = 5, Started = 6, Series = 7, Files = 8, PACSJobID = 9 };

    QOperationStateScreen(QWidget *parent = 0);
    ~QOperationStateScreen();

protected:
    
    
    void closeEvent(QCloseEvent *ce);

private slots:
    
    void newPACSJobEnqueued(PACSJobPointer);

    
    void PACSJobStarted(PACSJobPointer);

    
    void PACSJobFinished(PACSJobPointer);

    
    void PACSJobCancelled(PACSJobPointer pacsJob);

    
    void DICOMFileCommit(PACSJobPointer pacsJob, int numberOfImages);

    
    void DICOMSeriesCommit(PACSJobPointer pacsJob, int numberOfSeries);

    
    void clearList();

    
    void cancelAllRequests();

    
    void cancelSelectedRequests();

    
    void requestedCancelPACSJob(PACSJobPointer);

private:
    QString m_currentProcessingStudyUID;
    QHash<int, PACSJobPointer> m_PACSJobPendingToFinish;

private:
    
    void createConnections();

    
    void insertNewPACSJob(PACSJobPointer pacsJob);

    
    Study* getStudyFromPACSJob(PACSJobPointer pacsJob);

    
    
    
    QString getPACSJobStatusResume(PACSJobPointer pacsJob);

    
    QTreeWidgetItem* getQTreeWidgetItemByPACSJobId(int pacsJobID);
};

};

#endif
