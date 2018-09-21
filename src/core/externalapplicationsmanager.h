#ifndef EXTERNALAPPLICATIONSMANAGER_H
#define EXTERNALAPPLICATIONSMANAGER_H

#include "singleton.h"

#include <QObject>
#include <QList>
#include <QHash>

namespace dview {

class Volume;
class ExternalApplication;

 
                                                   
  
                                                                                                   
  
                                                                                               
  
                                                                                                                                                
  
class ExternalApplicationsManager : public QObject, public Singleton<ExternalApplicationsManager>
{
    Q_OBJECT
public:
    
    
    QList<ExternalApplication> getApplications() const;
    
    
    void setApplications(const QList<ExternalApplication> &applications);

    
    
    
    void cleanParameters();
    
    
    
    
    
    
    void setParameters(Volume* volume);
    
    
    const QHash<QString, QString>& getParameters() const;

    
    
    
    
    
    bool launch(const ExternalApplication &application) const;

protected:
    friend class Singleton<ExternalApplicationsManager>;
    explicit ExternalApplicationsManager(QObject *parent = 0);
    ~ExternalApplicationsManager();

signals:
    
    void onApplicationsChanged();

private:
    QHash<QString,QString> m_parameters;

};

}

#endif 
