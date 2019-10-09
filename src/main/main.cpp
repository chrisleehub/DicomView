#include "logging.h"
#include "easylogging++.h"
INITIALIZE_EASYLOGGINGPP

#include "qapplicationmainwindow.h"

#include "statswatcher.h"
#include "extensions.h"
#include "extensionmediatorfactory.h"
#include "diagnosistests.h"
#include "syncactionsregister.h"

#include "dicomviewerapplication.h"

#include <djdecode.h>
#include <dcrledrg.h>
#include "applicationtranslationsloader.h"

#include "coresettings.h"
#include "inputoutputsettings.h"
#include "interfacesettings.h"
#include "shortcuts.h"
#include "dicomviewerapplicationcommandline.h"
#include "loggingoutputwindow.h"
#include "vtkinit.h"

#ifndef NO_CRASH_REPORTER
#include "crashhandler.h"
#endif

#include <QApplication>
#include <QLabel>
#include <QLocale>
#include <QTextCodec>
#include <QDir>
#include <QMessageBox>
#include <QLibraryInfo>
#include <QScreen>
#include <qtsingleapplication.h>

#include <QVTKWidget.h>
#include <vtkNew.h>
#include <vtkOutputWindow.h>
#include <vtkOverrideInformation.h>
#include <vtkOverrideInformationCollection.h>

typedef dview::SingletonPointer<dview::DicomViewerApplicationCommandLine> DicomViewerSingleApplicationCommandLineSingleton;

void initQtPluginsDirectory()
{
#ifdef Q_OS_WIN32
    QCoreApplication::addLibraryPath(QCoreApplication::applicationDirPath() + "/plugins");
#endif
}

void sendToFirstDicomViewerInstanceCommandLineOptions(QtSingleApplication &app)
{
    QString errorInvalidCommanLineArguments;

    if (!app.sendMessage(app.arguments().join(";"), 10000))
    {
        ERROR_LOG("No s'ha pogut enviar a la instancia principal la llista d'arguments, sembla que l'instancia principal no respon.");
        QMessageBox::critical(NULL, dview::ApplicationNameString, QObject::tr("%1 is already running, but is not responding. "
            "To open %1, you must first close the existing %1 process, or restart your system.").arg(dview::ApplicationNameString));
    }
    else
    {
        INFO_LOG("S'ha enviat correctament a la instancia principal els arguments de la línia de comandes.");
    }
}

int main(int argc, char *argv[])
{
    
    {
        QVariant cfgValue = dview::Settings().getValue(dview::CoreSettings::ScaleFactor);
        bool exists;
        int scaleFactor = cfgValue.toInt(&exists);
        if (exists && scaleFactor != 1) { 
            QString envVar = QString::number(1 + (scaleFactor * 0.125),'f', 3);
            qputenv("QT_SCALE_FACTOR", envVar.toUtf8());
            QGuiApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
        }
    }

    
    

    QtSingleApplication app(argc, argv);
    

    dview::beginLogging();
    
    INFO_LOG("==================================================== BEGIN DICOMVIEWER ====================================================");
    INFO_LOG(QString("%1 Version %2 BuildID %3").arg(dview::ApplicationNameString).arg(dview::DicomViewerVersionString).arg(dview::DicomViewerBuildID));
    
    
    dview::LoggingOutputWindow *loggingOutputWindow = dview::LoggingOutputWindow::New();
    vtkOutputWindow::SetInstance(loggingOutputWindow);
    loggingOutputWindow->Delete();


    QPixmap splashPixmap;
    #ifdef DICOMVIEWER_LITE
    splashPixmap.load(":/images/splash-lite.svg");
    #else
    splashPixmap.load(":/images/splash.svg");
    #endif
    
    QLabel splash(0, Qt::Tool|Qt::FramelessWindowHint);
    splash.setAttribute(Qt::WA_TranslucentBackground);
    splash.setPixmap(splashPixmap);
    splash.resize(splashPixmap.size());
    splash.move(QGuiApplication::primaryScreen()->geometry().center() - splash.rect().center());

    if (!app.isRunning())
    {
        splash.show();
    }
    app.setOrganizationName(dview::OrganizationNameString);
    app.setOrganizationDomain(dview::OrganizationDomainString);
    app.setApplicationName(dview::ApplicationNameString);
    app.setApplicationVersion(dview::DicomViewerVersionString);

#ifndef NO_CRASH_REPORTER
    
    
    CrashHandler *crashHandler = new CrashHandler();
    Q_UNUSED(crashHandler);
#endif



    
    dview::CoreSettings coreSettings;
    dview::InputOutputSettings inputoutputSettings;
    dview::InterfaceSettings interfaceSettings;
    dview::Shortcuts shortcuts;

    coreSettings.init();
    inputoutputSettings.init();
    interfaceSettings.init();
    shortcuts.init();

    initQtPluginsDirectory();
    dview::SyncActionsRegister::registerSyncActions();

    
    
    
    
    DJDecoderRegistration::registerCodecs();
    DcmRLEDecoderRegistration::registerCodecs();

    
    
    QStringList commandLineArgumentsList = app.arguments();

    QString commandLineCall = commandLineArgumentsList.join(" ");
    INFO_LOG("Iniciada nova instancia DicomViewer amb el seguents arguments de linia de comandes " + commandLineCall);

    if (commandLineArgumentsList.count() > 1)
    {
        
        
        QString errorInvalidCommanLineArguments;
        if (!DicomViewerSingleApplicationCommandLineSingleton::instance()->parse(commandLineArgumentsList, errorInvalidCommanLineArguments))
        {
            QString invalidCommandLine = QObject::tr("There were errors invoking %1 from the command line with the following call:\n\n%2")
                                                     .arg(dview::ApplicationNameString).arg(commandLineCall) + "\n\n";
            invalidCommandLine += QObject::tr("Detected errors: ") + errorInvalidCommanLineArguments + "\n\n";
            invalidCommandLine += DicomViewerSingleApplicationCommandLineSingleton::instance()->getDicomViewerApplicationCommandLineParser().helpText();
            QMessageBox::warning(NULL, dview::ApplicationNameString, invalidCommandLine);

            ERROR_LOG("Arguments de linia de comandes invalids, error : " + errorInvalidCommanLineArguments);

            
            if (app.isRunning())
            {
                return 0;
            }
        }
    }

    int returnValue;
    if (app.isRunning())
    {
        
        INFO_LOG("Hi ha una altra instancia de dicomviewer executant-se. S'enviaran els arguments de la linia de comandes a la instancia principal.");

        sendToFirstDicomViewerInstanceCommandLineOptions(app);

        returnValue = 0;
    }
    else
    {
        
        try
        {
            dview::QApplicationMainWindow *mainWin = new dview::QApplicationMainWindow;
            
            QObject::connect(&app, SIGNAL(messageReceived(QString)), DicomViewerSingleApplicationCommandLineSingleton::instance(), SLOT(parseAndRun(QString)));

            INFO_LOG("Creada finestra principal");

            mainWin->show();
            mainWin->checkNewVersionAndShowReleaseNotes();

#ifdef DICOMVIEWER_CE
        mainWin->showMedicalDeviceInformationDialog();
#endif 

            QObject::connect(&app, SIGNAL(lastWindowClosed()),
                             &app, SLOT(quit()));
            splash.close();

            
            
            if (commandLineArgumentsList.count() > 1)
            {
                QString errorInvalidCommanLineArguments;
                DicomViewerSingleApplicationCommandLineSingleton::instance()->parseAndRun(commandLineArgumentsList, errorInvalidCommanLineArguments);
            }

            returnValue = app.exec();
        }
        
        
        catch (int i)
        {
            returnValue = i;
        }
    }


    
    INFO_LOG(QString("%1 Version %2 BuildID %3, returnValue %4").arg(dview::ApplicationNameString).arg(dview::DicomViewerVersionString)
             .arg(dview::DicomViewerBuildID).arg(returnValue));
    INFO_LOG("===================================================== END DicomViewer =====================================================");

    return returnValue;
}
