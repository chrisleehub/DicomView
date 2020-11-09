#include "applicationversionchecker.h"

#include "applicationupdatechecker.h"
#include "coresettings.h"
#include "logging.h"
#include "qreleasenotes.h"
#include "dicomviewerapplication.h"

#include <QFile>
#include <QDate>
#include <QMessageBox>
#include <QRegularExpression>

namespace dview {

namespace {


bool isDevelopmentMode()
{
    return DicomViewerVersionString.contains("devel");
}


bool isNewVersionInstalled()
{
    QString lastReleaseNotesVersionShown = Settings().getValue(CoreSettings::LastReleaseNotesVersionShown).toString();
    return ApplicationVersionChecker::isNewerVersion(DicomViewerVersionString, lastReleaseNotesVersionShown);
}


QUrl getLocalReleaseNotesUrl()
{
    
    QString path = installationPath() + "/releasenotes/recentchangelog.html";

    if (!QFile::exists(path))
    {
        
        path = sourcePath() + "/releasenotes/recentchangelog.html";
    }

    return QUrl::fromLocalFile(path);
}


bool checkLocalReleaseNotesUrl(const QUrl &url)
{
    return QFile::exists(url.toLocalFile());
}


bool isOnlineCheckDisabled()
{
    return Settings().getValue(CoreSettings::DontCheckNewVersionsOnline).toBool();
}


bool checkTimeInterval()
{
    Settings settings;
    QString lastVersionCheckedDate = settings.getValue(CoreSettings::LastVersionCheckedDate).toString();
    int checkVersionInterval = settings.getValue(CoreSettings::CheckVersionInterval).toInt();

    QDate today = QDate::currentDate();
    QDate lastTime = QDate::fromString(lastVersionCheckedDate, QString("yyyyMMdd"));

    int daysElapsed = checkVersionInterval; 

    if (lastTime.isValid())
    {
        daysElapsed = lastTime.daysTo(today);
    }

    return daysElapsed >= checkVersionInterval;
}


void checkOnline()
{
    ApplicationUpdateChecker *updateChecker = new ApplicationUpdateChecker();

    QObject::connect(updateChecker, &ApplicationUpdateChecker::checkFinished, [=] {
        Settings settings;
        settings.setValue(CoreSettings::LastVersionCheckedDate, QDate::currentDate().toString(QString("yyyyMMdd")));
        QString lastVersionChecked = settings.getValue(CoreSettings::LastVersionChecked).toString();

        if (updateChecker->isNewVersionAvailable())
        {

            if (lastVersionChecked != updateChecker->getVersion())
            {
                settings.setValue(CoreSettings::LastVersionChecked, updateChecker->getVersion());
                bool neverShowNewVersionReleaseNotes = settings.getValue(CoreSettings::NeverShowNewVersionReleaseNotes).toBool();

                if (neverShowNewVersionReleaseNotes)
                {
                    INFO_LOG("Not showing new version notes because the user doesn't want it.");
                }
                else
                {
                    INFO_LOG(QString("Showing new version notes from %1").arg(updateChecker->getReleaseNotesUrl()));

                    QReleaseNotes *releaseNotes = new QReleaseNotes();
                    releaseNotes->setDontShowVisible(true);
                    releaseNotes->setWindowTitle(QObject::tr("New Version Available"));
                    releaseNotes->showIfUrlLoadsSuccessfully(updateChecker->getReleaseNotesUrl());
                }
            }
            else
            {
                INFO_LOG("Not showing new version notes because they have been previously shown.");
            }

        }
        else
        {
            if (lastVersionChecked.isEmpty())
            {
                settings.setValue(CoreSettings::LastVersionChecked, DicomViewerVersionString);
            }

            if (!updateChecker->isOnlineCheckOk())
            {
                ERROR_LOG("Error in version check:");
                ERROR_LOG(updateChecker->getErrorDescription());
            }
        }

        delete updateChecker;
    });

    updateChecker->checkForUpdates();
}

}

void ApplicationVersionChecker::checkAndShowReleaseNotes()
{
    if (isDevelopmentMode())
    {
        return; 
    }

    if (isNewVersionInstalled())
    {
        

        
        Settings().setValue(CoreSettings::LastReleaseNotesVersionShown, DicomViewerVersionString);

        QUrl url = getLocalReleaseNotesUrl();
        if (checkLocalReleaseNotesUrl(url))
        {
            showLocalReleaseNotes();
            return;
        }
    }

    

    if (isOnlineCheckDisabled())
    {
        INFO_LOG("Online update check disabled in settings.");
        return;
    }

    if (checkTimeInterval())
    {
        checkOnline();
    }
}

void ApplicationVersionChecker::showLocalReleaseNotes()
{
    QUrl url = getLocalReleaseNotesUrl();

    if (checkLocalReleaseNotesUrl(url))
    {
        QReleaseNotes *releaseNotes = new QReleaseNotes();
        releaseNotes->setDontShowVisible(false);
        releaseNotes->setWindowTitle(QObject::tr("Release Notes"));
        releaseNotes->showIfUrlLoadsSuccessfully(url);
    }
    else
    {
        WARN_LOG(QString("Release notes for the current version not found at %1").arg(url.toString()));

        QMessageBox::warning(nullptr, QObject::tr("Error"), QObject::tr("Release notes for the current version not found."),
                             QMessageBox::Ok, QMessageBox::NoButton);
    }
}

void ApplicationVersionChecker::setCheckVersionInterval(int days)
{
    if (days > 0)
    {
        Settings().setValue(CoreSettings::CheckVersionInterval, days);
    }
}

bool ApplicationVersionChecker::isNewerVersion(const QString &currentVersion, const QString &oldVersion)
{
    if (currentVersion.isEmpty()) return false;
    if (oldVersion.isEmpty()) return true;

    
    
    auto currentVersionParts = currentVersion.splitRef('-');
    auto oldVersionParts = oldVersion.splitRef('-');

    
    auto currentVersionNumber = currentVersionParts[0];
    auto oldVersionNumber = oldVersionParts[0];

    
    auto currentVersionNumberParts = currentVersionNumber.split('.');
    auto oldVersionNumberParts = oldVersionNumber.split('.');

    for (int i = 0; i < std::min(currentVersionNumberParts.size(), oldVersionNumberParts.size()); i++)
    {
        int current = currentVersionNumberParts[i].toInt();
        int old = oldVersionNumberParts[i].toInt();

        if (current > old) return true;
        if (current < old) return false;
    }

    
    if (currentVersionNumberParts.size() > oldVersionNumberParts.size()) return true;
    if (currentVersionNumberParts.size() < oldVersionNumberParts.size()) return false;

    
    if (currentVersionParts.size() == 1 && oldVersionParts.size() == 1) return false;   
    if (currentVersionParts.size() == 1 && oldVersionParts.size() > 1) return true;     
    if (currentVersionParts.size() > 1 && oldVersionParts.size() == 1) return false;    

    
    QRegularExpression suffixRegularExpression("(devel|alpha|beta|RC)(\\d*)", QRegularExpression::CaseInsensitiveOption);
    auto currentMatch = suffixRegularExpression.match(currentVersionParts[1]);
    auto oldMatch = suffixRegularExpression.match(oldVersionParts[1]);

    if (!currentMatch.hasMatch() || !oldMatch.hasMatch()) return false; 

    QVector<QString> suffixes{"devel", "alpha", "beta", "RC"};
    int currentSuffixIndex = suffixes.indexOf(currentMatch.captured(1));
    int oldSuffixIndex = suffixes.indexOf(oldMatch.captured(1));

    if (currentSuffixIndex > oldSuffixIndex) return true;
    if (currentSuffixIndex < oldSuffixIndex) return false;

    
    int currentSuffixNumber = currentMatch.captured(2).toInt();
    int oldSuffixNumber = oldMatch.captured(2).toInt();

    return currentSuffixNumber > oldSuffixNumber;
}

} 
