#ifndef MAINWINDOW_H
#define MAINWINDOW_H


#include <QMainWindow>
#include <QStringList>


class QAction;
class QMenu;
class QCloseEvent;
class QShowEvent;
class QLabel;
class QProgressDialog;
class QWidgetAction;
class QShortcut;

namespace dview {

class ExtensionWorkspace;
class ExtensionHandler;
class ExtensionContext;
class QLogViewer;
class Patient;
class StatsWatcher;
class ExternalApplication;

class QApplicationMainWindow : public QMainWindow {
Q_OBJECT
public:
    
    QApplicationMainWindow(QWidget *parent = 0);

    ~QApplicationMainWindow();

    
    void checkNewVersionAndShowReleaseNotes();

    
    
    
    void setPatient(Patient *patient);

    
    
    QApplicationMainWindow* setPatientInNewWindow(Patient *patient);

    
    Patient* getCurrentPatient();

    
    unsigned int getCountQApplicationMainWindow();

    
    static QList<QApplicationMainWindow*> getQApplicationMainWindows();

    
    static QApplicationMainWindow* getActiveApplicationMainWindow();

    
    ExtensionWorkspace* getExtensionWorkspace();

    
    void connectPatientVolumesToNotifier(Patient *patient);

#ifdef DICOMVIEWER_CE
    
    void showMedicalDeviceInformationDialog();

public slots:
    
    void showMedicalDeviceInformationDialogUnconditionally();
#endif 

protected:
    
    virtual void closeEvent(QCloseEvent *event);

    virtual void resizeEvent(QResizeEvent *event);

private:
    
    void createActions();

    
    void createMenus();

    
    void createLanguageMenu();

    
    QAction* createLanguageAction(const QString &language, const QString &locale);

    
    
    void killBill();

    
    void readSettings();

    
    void writeSettings();

    
    
    void enableExtensions();

    
    void markAsBetaVersion();

    
    void updateBetaVersionTextPosition();

    
    void sendRequestRetrieveStudyByUidToLocalDicomViewer(QString studyInstanceUid);

    
    void sendRequestRetrieveStudyWithAccessionNumberToLocalDicomViewer(QString accessionNumber);


private slots:
    
    
    
    void updateVolumeLoadProgressNotification(int progress);

    
    void showBetaVersionDialog();

    
    QApplicationMainWindow* openBlankWindow();

    
    void about();

    
    void switchToLanguage(QString locale);

    
    
    
    void launchExternalApplication(int i);

    
    void maximizeMultipleScreens();

    
    void moveToDesktop(int screenIndex);
    
    void moveToPreviousDesktop();
    
    void moveToNextDesktop();

    
    
    void showConfigurationDialog();

    void newCommandLineOptionsToRun();

    
    void openUserGuide();

    
    void openQuickStartGuide();

    
    void openShortcutsGuide();

    
    void openReleaseNotes();

    
    void showDiagnosisTestDialog();

    
    void updateWindowTitle();

    
    
    
    
    
    void createExternalApplicationsMenu();

private:
    
    ExtensionWorkspace *m_extensionWorkspace;

    
    ExtensionHandler *m_extensionHandler;

    
    QMenu *m_fileMenu;
    QMenu *m_visualizationMenu;
    QMenu *m_windowMenu;
    QMenu *m_languageMenu;
    QMenu *m_externalApplicationsMenu;
    QMenu *m_helpMenu;
    QMenu *m_toolsMenu;
    QMenu *m_moveWindowToDesktopMenu;

    
    QAction *m_localDatabaseAction;
    QAction *m_pacsAction;
    QAction *m_openDICOMDIRAction;

    QAction *m_newAction;
    QAction *m_openAction;
    QAction *m_openDirAction;
    QAction *m_closeAction;
    QAction *m_exitAction;
    QAction *m_aboutAction;
    QAction *m_maximizeAction;
    QAction *m_moveToPreviousDesktopAction;
    QAction *m_moveToNextDesktopAction;
    QWidgetAction *m_moveToDesktopAction;

    QAction *m_logViewerAction;
    QAction *m_configurationAction;
    QAction *m_openUserGuideAction;
    QAction *m_openQuickStartGuideAction;
    QAction *m_openShortcutsGuideAction;
#ifdef DICOMVIEWER_CE
    QAction *m_showMedicalDeviceInformationAction;
#endif 
    QAction *m_openReleaseNotesAction;
    QAction *m_runDiagnosisTestsAction;
    QAction *m_showPatientIdentificationInWindowTitleAction;

    QLabel *m_betaVersionMenuText;

    QList<QAction*> m_actionsList;

    
    QLogViewer *m_logViewer;

    
    Patient *m_patient;

    bool m_isBetaVersion;

    
    QProgressDialog *m_progressDialog;

    
    StatsWatcher *m_statsWatcher;

};

}; 

#endif
