#ifndef DVIEWAPPLICATIONUPDATECHECKER_H
#define DVIEWAPPLICATIONUPDATECHECKER_H

#include <QObject>
class QTimer;
class QUrl;
class QNetworkReply;
class QNetworkAccessManager;

namespace dview {

 
                                                                                                                                                
   
class ApplicationUpdateChecker : public QObject {
Q_OBJECT

public:
    
    ApplicationUpdateChecker(QObject *parent = 0);
    
    ~ApplicationUpdateChecker();
    
    
    QString getReleaseNotesUrl() const;
    
    QString getVersion() const;
    
    bool isNewVersionAvailable() const;

    
    bool isOnlineCheckOk() const;
    
    QString getErrorDescription() const;

    
    void setTimeout(int milliseconds);
    
    int getTimout() const;

    
    
    bool isChecking() const;

public slots:
    
    void checkForUpdates();

signals:
    
    void checkFinished();

private:
    
    QString createWebServiceUrl();
    
    void setProxy(const QUrl &url);

    
    void setCheckFinished();

    
    void parseWebServiceReply(QNetworkReply *reply);
    
    void parseJSON(const QString &json);

protected:
    virtual void performOnlinePetition(const QUrl &url);
    virtual QString readReplyData(QNetworkReply *reply);

protected slots:
    
    void checkForUpdatesReply(QNetworkReply *reply);
    
    
    void checkForUpdatesReplyTimeout();

private:
    
    bool m_checkFinished;

    
    QTimer *m_timeoutTimer;

    
    QNetworkAccessManager *m_manager;

    
    QString m_checkedVersion;
    
    QString m_releaseNotesURL;
    
    bool m_updateAvailable;

    
    bool m_checkOk;
    QString m_errorDescription;

    
    bool m_isChecking;
};

} 

#endif 
