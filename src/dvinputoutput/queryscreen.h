#ifndef DVIEWQUERYSCREEN_H
#define DVIEWQUERYSCREEN_H

#include "ui_queryscreenbase.h"

namespace dview {

class Status;
class QCreateDicomdir;
class DicomMask;
class QOperationStateScreen;
class StatsWatcher;
class RISRequestManager;
class PacsDevice;

 
                                                                                                                                  
   
class QueryScreen : public QDialog, private Ui::QueryScreenBase {
Q_OBJECT
public:
    QueryScreen(QWidget *parent = 0);
    ~QueryScreen();

    
    RISRequestManager* getRISRequestManager() const;

    
    
    
    
    
    
    
    
    
    
    
    
    
    void retrieveStudy(QInputOutputPacsWidget::ActionsAfterRetrieve actionAfterRetrieve, const PacsDevice &pacsDevice, Study *study);

public slots:
    
    void openDicomdir();

    
    void updateConfiguration(const QString &configuration);

    
    void bringToFront();

    
    
    
    void showPACSTab();

    
    void showLocalExams();

    
    void clearTexts();

    
    
    void sendDicomObjectsToPacs(PacsDevice pacsDevice, QList<Image*> images);

    
    void viewStudyFromDatabase(QString studyInstanceUID);

    
    void loadStudyFromDatabase(QString studyInstanceUID);

signals:
    
    
    void selectedPatients(QList<Patient*> selectedPatients, bool loadOnly = false);

    
    void studyRetrieveFailed(QString studyInstanceUID);

    
    void studyRetrieveFinished(QString studyInstanceUID);

    
    void studyRetrieveStarted(QString studyInstanceUID);

    
    void studyRetrieveCancelled(QString studyInstanceUID);

    
    void closed();

protected:
    
    
    void closeEvent(QCloseEvent *event);

private slots:
    
    void searchStudy();

    
    
    void refreshTab(int index);

    
    void setAdvancedSearchVisible(bool visible);

#ifndef DICOMVIEWER_LITE
    
    void showOperationStateScreen();
#endif

    
    
    void viewPatients(QList<Patient*>, bool loadOnly = false);

    
    void studyRetrieveFailedSlot(QString studyInstanceUID);

    
    void studyRetrieveFinishedSlot(QString studyInstanceUID);

    
    void studyRetrieveStartedSlot(QString studyInstanceUID);

    
    void studyRetrieveCancelledSlot(QString studyInstanceUID);

    
    
    void newPACSJobEnqueued(PACSJobPointer pacsJob);

    
    
    void pacsJobFinishedOrCancelled(PACSJobPointer pacsJob);

    
    
    void updatePACSNodesVisibility();

private:
#ifdef DICOMVIEWER_LITE
    
    enum TabType { PACSQueryTab = -1, LocalDataBaseTab = 0, DICOMDIRTab = 1 };
#else
    enum TabType { LocalDataBaseTab = 0, PACSQueryTab = 1, DICOMDIRTab = 2 };
#endif

    
    void createConnections();

    
    
    DicomMask buildDicomMask();

    
    void checkRequirements();

    
    
    void checkDatabaseImageIntegrity();

    
    
    void checkIncomingConnectionsPacsPortNotInUse();

    
    void initialize();

    
    void readSettings();

    
    void writeSettings();

private:
    QCreateDicomdir *m_qcreateDicomdir;

    StatsWatcher *m_statsWatcher;

    
    QStringList m_studyRequestedToRetrieveFromPublicMethod;
#ifndef DICOMVIEWER_LITE
    QOperationStateScreen *m_operationStateScreen;
    RISRequestManager *m_risRequestManager;
#endif

    
    int m_PACSJobsPendingToFinish;
};

};

#endif
