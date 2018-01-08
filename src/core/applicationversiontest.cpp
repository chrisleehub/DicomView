
#include "applicationversiontest.h"
#include "dicomviewerapplication.h"
#include "applicationupdatechecker.h"

#include <QString>
#include <QThread>

namespace dview {

ApplicationVersionTest::ApplicationVersionTest(QObject *parent)
 : DiagnosisTest(parent)
{
}

ApplicationVersionTest::~ApplicationVersionTest()
{
}

DiagnosisTestResult ApplicationVersionTest::run()
{
    
    onlineCheck();

    DiagnosisTestResult result;

    if (m_onlineCheckOk)
    {
        if (m_newVersionAvailable)
        {
            DiagnosisTestProblem problem;
            problem.setState(DiagnosisTestProblem::Warning);
            problem.setDescription(tr("There is a new version available"));
            problem.setSolution(tr("Contact technical service to request the software update"));
            result.addWarning(problem);
        }
    }
    else
    {
        
        DiagnosisTestProblem problem;
        problem.setState(DiagnosisTestProblem::Error);
        QRegExp url("http://[\\S]+", Qt::CaseSensitive);
        problem.setDescription(m_olineCheckerErrorDescription.remove(url));
        
        problem.setSolution("");
        result.addError(problem);
    } 

    return result;
}

QString ApplicationVersionTest::getDescription() const
{
    return tr("%1 is updated to the last version").arg(ApplicationNameString);
}

void ApplicationVersionTest::onlineCheck()
{
    ApplicationUpdateChecker onlineChecker;
    QThread onlineCheckerThread;
    
    onlineChecker.moveToThread(&onlineCheckerThread);
    
    connect(&onlineChecker, SIGNAL(checkFinished()), &onlineCheckerThread, SLOT(quit()), Qt::DirectConnection);
    
    connect(this, SIGNAL(startCheckForUpdates()), &onlineChecker, SLOT(checkForUpdates()));

    
    onlineCheckerThread.start();
    emit startCheckForUpdates();
    onlineCheckerThread.wait();

    m_onlineCheckOk = onlineChecker.isOnlineCheckOk();
    m_newVersionAvailable = onlineChecker.isNewVersionAvailable();
    m_olineCheckerErrorDescription = onlineChecker.getErrorDescription();
}

}
