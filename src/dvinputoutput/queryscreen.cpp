#include "queryscreen.h"

#include <QMessageBox>
#include <QCloseEvent>
#include <QMovie>

#include "qpacslist.h"
#include "inputoutputsettings.h"
#include "pacsdevicemanager.h"
#include "logging.h"
#include "qcreatedicomdir.h"
#include "dicommask.h"
#include "qoperationstatescreen.h"
#include "localdatabasemanager.h"
#include "patient.h"
#include "dicomviewerapplication.h"
#include "statswatcher.h"
#include "pacsdevice.h"
#include "risrequestmanager.h"
#include "pacsmanager.h"
#include "retrievedicomfilesfrompacsjob.h"
#include "portinuse.h"

#ifdef _WIN32
#include <windows.h>
#include <winbase.h>
#endif

namespace dview {

QueryScreen::QueryScreen(QWidget *parent)
 : QDialog(parent)
{
    setupUi(this);
    setWindowFlags(Qt::Widget);

    
    initialize();
    
    createConnections();
    
    checkRequirements();

    readSettings();
    
    m_qInputOutputLocalDatabaseWidget->queryStudy(DicomMask());

    
#ifdef DICOMVIEWER_LITE
    m_showPACSNodesPushButton->hide();
    m_operationListPushButton->hide();
    m_createDICOMDIRPushButton->hide();
    m_advancedSearchPushButton->hide();
    
    m_tab->removeTab(1);
#else
    
    
    
    if (Settings().getValue(InputOutputSettings::ListenToRISRequests).toBool())
    {
        m_risRequestManager->listen();
    }
#endif

    m_statsWatcher = new StatsWatcher("QueryScreen", this);
    m_statsWatcher->addClicksCounter(m_operationListPushButton);
    m_statsWatcher->addClicksCounter(m_showPACSNodesPushButton);
    m_statsWatcher->addClicksCounter(m_createDICOMDIRPushButton);
    m_statsWatcher->addClicksCounter(m_advancedSearchPushButton);
    m_statsWatcher->addClicksCounter(m_clearPushButton);
    m_statsWatcher->addClicksCounter(m_createDICOMDIRPushButton);
}

QueryScreen::~QueryScreen()
{
#ifndef DICOMVIEWER_LITE

    Settings settings;
    settings.setValue(InputOutputSettings::QueryScreenPACSListIsVisible, m_showPACSNodesPushButton->isChecked());

    if (PacsManagerSingleton::instance()->isExecutingPACSJob())
    {
        
        PacsManagerSingleton::instance()->requestCancelAllPACSJobs();
    }

    delete m_risRequestManager;
#endif

    
    
    this->close();
}

RISRequestManager* QueryScreen::getRISRequestManager() const
{
    return m_risRequestManager;
}

void QueryScreen::initialize()
{
    m_qcreateDicomdir = new dview::QCreateDicomdir(this);
#ifndef DICOMVIEWER_LITE
    
    
    m_operationStateScreen = new dview::QOperationStateScreen(this);

    if (Settings().getValue(InputOutputSettings::ListenToRISRequests).toBool())
    {
        m_risRequestManager = new RISRequestManager();
    }
    else
    {
        m_risRequestManager = NULL;
    }
#endif
    
    m_qInputOutputLocalDatabaseWidget->setQCreateDicomdir(m_qcreateDicomdir);

    QMovie *operationAnimation = new QMovie(this);
    operationAnimation->setFileName(":/images/animations/loader.gif");
    m_operationAnimation->setMovie(operationAnimation);
    operationAnimation->start();

    m_qadvancedSearchWidget->hide();
    m_operationAnimation->hide();
    m_labelOperation->hide();
    refreshTab(LocalDataBaseTab);

    m_PACSJobsPendingToFinish = 0;
}

void QueryScreen::createConnections()
{
    
    connect(m_searchButton, SIGNAL(clicked()), SLOT(searchStudy()));
    connect(m_clearPushButton, SIGNAL(clicked()), SLOT(clearTexts()));
#ifndef DICOMVIEWER_LITE
    connect(m_operationListPushButton, SIGNAL(clicked()), SLOT(showOperationStateScreen()));
    connect(m_showPACSNodesPushButton, SIGNAL(toggled(bool)), SLOT(updatePACSNodesVisibility()));
    connect(PacsManagerSingleton::instance(), &PacsManager::newPACSJobEnqueued, this, &QueryScreen::newPACSJobEnqueued);
    if (m_risRequestManager != NULL)
    {
        
        connect(m_risRequestManager, SIGNAL(viewStudyRetrievedFromRISRequest(QString)), SLOT(viewStudyFromDatabase(QString)));
        connect(m_risRequestManager, SIGNAL(loadStudyRetrievedFromRISRequest(QString)), SLOT(loadStudyFromDatabase(QString)));
    }
#endif
    connect(m_createDICOMDIRPushButton, SIGNAL(clicked()), m_qcreateDicomdir, SLOT(show()));

    
    connect(m_tab, SIGNAL(currentChanged(int)), SLOT(refreshTab(int)));

    
    connect(m_advancedSearchPushButton, SIGNAL(toggled(bool)), SLOT(setAdvancedSearchVisible(bool)));

    connect(m_qInputOutputDicomdirWidget, SIGNAL(clearSearchTexts()), SLOT(clearTexts()));
    connect(m_qInputOutputDicomdirWidget, SIGNAL(viewPatients(QList<Patient*>)), SLOT(viewPatients(QList<Patient*>)));
    connect(m_qInputOutputDicomdirWidget, SIGNAL(studyRetrieved(QString)), m_qInputOutputLocalDatabaseWidget, SLOT(addStudyToQStudyTreeWidget(QString)));

    connect(m_qInputOutputLocalDatabaseWidget, SIGNAL(viewPatients(QList<Patient*>, bool)), SLOT(viewPatients(QList<Patient*>, bool)));

    connect(m_qInputOutputPacsWidget, SIGNAL(viewRetrievedStudy(QString)), SLOT(viewStudyFromDatabase(QString)));
    connect(m_qInputOutputPacsWidget, SIGNAL(loadRetrievedStudy(QString)), SLOT(loadStudyFromDatabase(QString)));

    
    connect(m_qInputOutputPacsWidget, SIGNAL(studyRetrieveFinished(QString)), m_qInputOutputLocalDatabaseWidget, SLOT(addStudyToQStudyTreeWidget(QString)));

    connect(m_qInputOutputPacsWidget, SIGNAL(studyRetrieveFinished(QString)), SLOT(studyRetrieveFinishedSlot(QString)));
    connect(m_qInputOutputPacsWidget, SIGNAL(studyRetrieveFailed(QString)), SLOT(studyRetrieveFailedSlot(QString)));
    connect(m_qInputOutputPacsWidget, SIGNAL(studyRetrieveStarted(QString)), SLOT(studyRetrieveStartedSlot(QString)));
    connect(m_qInputOutputPacsWidget, SIGNAL(studyRetrieveCancelled(QString)), SLOT(studyRetrieveCancelledSlot(QString)));
}

void QueryScreen::checkRequirements()
{
    
    
    checkDatabaseImageIntegrity();
    
    checkIncomingConnectionsPacsPortNotInUse();
}

void QueryScreen::checkIncomingConnectionsPacsPortNotInUse()
{
    int localPort = Settings().getValue(InputOutputSettings::IncomingDICOMConnectionsPort).toInt();

    if (PortInUse().isPortInUse(localPort))
    {
        QString message = tr("Port %1 for incoming connections from PACS is already in use by another application.").arg(localPort);
        message += "\n\n";
        message += tr("Unable to retrieve studies from PACS if the port is in use, please close the application that is using port %1 or change "
                      "the port for incoming connections from PACS in the configuration screen.").arg(localPort);

        QMessageBox::warning(this, ApplicationNameString, message);
    }
}

void QueryScreen::checkDatabaseImageIntegrity()
{
    LocalDatabaseManager localDatabaseManager;

    localDatabaseManager.deleteStudyBeingRetrieved();

    if (localDatabaseManager.getLastError() != LocalDatabaseManager::Ok)
    {
        ERROR_LOG("S'ha produït un error esborrant un estudi que no s'havia acabat de descarregar en la última execució");
    }
}

void QueryScreen::setAdvancedSearchVisible(bool visible)
{
    m_qadvancedSearchWidget->setVisible(visible);

    if (visible)
    {
        m_advancedSearchPushButton->setText(m_advancedSearchPushButton->text().replace(">>", "<<"));
    }
    else
    {
        m_qadvancedSearchWidget->clear();
        m_advancedSearchPushButton->setText(m_advancedSearchPushButton->text().replace("<<", ">>"));
    }
}

void QueryScreen::clearTexts()
{
    m_qbasicSearchWidget->clear();
    m_qadvancedSearchWidget->clear();
}

void QueryScreen::updateConfiguration(const QString &configuration)
{
    if (configuration == "Pacs/ListChanged")
    {
        m_PACSNodes->refresh();
    }
    else if (configuration == "Pacs/CacheCleared")
    {
        m_qInputOutputLocalDatabaseWidget->clear();
    }
}

void QueryScreen::bringToFront()
{
    this->show();
    if (this->isMinimized())
    {
        this->setWindowState(this->windowState() & ~Qt::WindowMinimized | Qt::WindowActive);
    }
    else
    {
        this->raise();
        this->activateWindow();
    }
}

void QueryScreen::showPACSTab()
{
    m_tab->setCurrentIndex(PACSQueryTab);
    bringToFront();
}

void QueryScreen::showLocalExams()
{
    m_tab->setCurrentIndex(LocalDataBaseTab);
    m_qbasicSearchWidget->clear();
    m_qbasicSearchWidget->setDefaultDate(QBasicSearchWidget::AnyDate);
    m_qadvancedSearchWidget->clear();
    m_qInputOutputLocalDatabaseWidget->queryStudy(DicomMask());
    bringToFront();
}

void QueryScreen::searchStudy()
{
    switch (m_tab->currentIndex())
    {
        case LocalDataBaseTab:
            m_qInputOutputLocalDatabaseWidget->queryStudy(buildDicomMask());
            break;

        case PACSQueryTab:
            m_qInputOutputPacsWidget->queryStudy(buildDicomMask(), m_PACSNodes->getSelectedPacs());
            break;

        case DICOMDIRTab:
            m_qInputOutputDicomdirWidget->queryStudy(buildDicomMask());
            break;
    }
}

void QueryScreen::viewStudyFromDatabase(QString studyInstanceUID)
{
    
    m_qInputOutputLocalDatabaseWidget->view(studyInstanceUID);
}

void QueryScreen::loadStudyFromDatabase(QString studyInstanceUID)
{
    
    m_qInputOutputLocalDatabaseWidget->view(studyInstanceUID, true);
}

void QueryScreen::sendDicomObjectsToPacs(PacsDevice pacsDevice, QList<Image*> images)
{
    m_qInputOutputLocalDatabaseWidget->sendDICOMFilesToPACS(pacsDevice, images);
}

void QueryScreen::refreshTab(int index)
{
    switch (index)
    {
        case LocalDataBaseTab:
                m_qbasicSearchWidget->setEnabledSeriesModality(true);
                m_qadvancedSearchWidget->setEnabled(false);
                break;

        case PACSQueryTab:
                m_qbasicSearchWidget->setEnabledSeriesModality(true);
                m_qadvancedSearchWidget->setEnabled(true);
                break;

        case DICOMDIRTab:
                m_qbasicSearchWidget->setEnabledSeriesModality(false);
                m_qadvancedSearchWidget->setEnabled(false);
                break;
    }
    updatePACSNodesVisibility();
}

void QueryScreen::updatePACSNodesVisibility()
{
    if (m_tab->currentIndex() == PACSQueryTab)
    {
        m_showPACSNodesPushButton->show();
        m_PACSNodes->setVisible(m_showPACSNodesPushButton->isChecked());
    }
    else
    {
        m_showPACSNodesPushButton->hide();
        m_PACSNodes->hide();
    }
}

void QueryScreen::viewPatients(QList<Patient*> listPatientsToView, bool loadOnly)
{
    
    
    if (!loadOnly)
    {
        
        this->close();
    }

    emit selectedPatients(listPatientsToView, loadOnly);
}

#ifndef DICOMVIEWER_LITE
void QueryScreen::showOperationStateScreen()
{
    if (!m_operationStateScreen->isVisible())
    {
        m_operationStateScreen->setVisible(true);
    }
    else
    {
        m_operationStateScreen->raise();
        m_operationStateScreen->activateWindow();
    }
}
#endif

void QueryScreen::openDicomdir()
{
    if (m_qInputOutputDicomdirWidget->openDicomdir())
    {
        this->bringToFront();
        
        m_tab->setCurrentIndex(DICOMDIRTab);
    }
}

DicomMask QueryScreen::buildDicomMask()
{
    return m_qbasicSearchWidget->buildDicomMask() + m_qadvancedSearchWidget->buildDicomMask();
}

void QueryScreen::closeEvent(QCloseEvent *event)
{
    
    writeSettings();

    
    
    
    
#ifndef DICOMVIEWER_LITE
    
    m_operationStateScreen->close();
#endif
    m_qcreateDicomdir->close();

    event->accept();

    emit closed();
}

void QueryScreen::readSettings()
{
    Settings settings;
    settings.restoreGeometry(InputOutputSettings::QueryScreenGeometry, this);
    
    
    

#ifndef DICOMVIEWER_LITE
    m_showPACSNodesPushButton->setChecked(settings.getValue(InputOutputSettings::QueryScreenPACSListIsVisible).toBool());
#endif
}

void QueryScreen::writeSettings()
{
    
    
    
    if (this->isVisible())
    {
        Settings settings;
        settings.saveGeometry(InputOutputSettings::QueryScreenGeometry, this);
    }
}

void QueryScreen::retrieveStudy(QInputOutputPacsWidget::ActionsAfterRetrieve actionAfterRetrieve, const PacsDevice &pacsDevice, Study *study)
{
    
    
    
    
    m_studyRequestedToRetrieveFromPublicMethod.append(study->getInstanceUID());

    m_qInputOutputPacsWidget->retrieve(pacsDevice, actionAfterRetrieve, study);
}

void QueryScreen::studyRetrieveFailedSlot(QString studyInstanceUID)
{
    if (m_studyRequestedToRetrieveFromPublicMethod.contains(studyInstanceUID))
    {
        
        m_studyRequestedToRetrieveFromPublicMethod.removeOne(studyInstanceUID);

        emit studyRetrieveFailed(studyInstanceUID);
    }
}

void QueryScreen::studyRetrieveFinishedSlot(QString studyInstanceUID)
{
    if (m_studyRequestedToRetrieveFromPublicMethod.contains(studyInstanceUID))
    {
        
        m_studyRequestedToRetrieveFromPublicMethod.removeOne(studyInstanceUID);

        emit studyRetrieveFinished(studyInstanceUID);
    }
}

void QueryScreen::studyRetrieveStartedSlot(QString studyInstanceUID)
{
    if (m_studyRequestedToRetrieveFromPublicMethod.contains(studyInstanceUID))
    {
        
        emit studyRetrieveStarted(studyInstanceUID);
    }
}

void QueryScreen::studyRetrieveCancelledSlot(QString studyInstanceUID)
{
    if (m_studyRequestedToRetrieveFromPublicMethod.contains(studyInstanceUID))
    {
        
        m_studyRequestedToRetrieveFromPublicMethod.removeOne(studyInstanceUID);

        emit studyRetrieveCancelled(studyInstanceUID);
    }
}
void QueryScreen::newPACSJobEnqueued(PACSJobPointer pacsJob)
{
    if (pacsJob->getPACSJobType() == PACSJob::SendDICOMFilesToPACSJobType || pacsJob->getPACSJobType() == PACSJob::RetrieveDICOMFilesFromPACSJobType)
    {
        m_operationAnimation->show();
        m_labelOperation->show();
        connect(pacsJob.data(), SIGNAL(PACSJobFinished(PACSJobPointer)), SLOT(pacsJobFinishedOrCancelled(PACSJobPointer)));
        connect(pacsJob.data(), SIGNAL(PACSJobCancelled(PACSJobPointer)), SLOT(pacsJobFinishedOrCancelled(PACSJobPointer)));

        
        m_PACSJobsPendingToFinish++;
    }
}

void QueryScreen::pacsJobFinishedOrCancelled(PACSJobPointer) {
    
    
    
    
    
    m_PACSJobsPendingToFinish--;

    if (m_PACSJobsPendingToFinish == 0)
    {
        m_operationAnimation->hide();
        m_labelOperation->hide();
    }
}

};
