#ifndef EXTERNALAPPLICATION_H
#define EXTERNALAPPLICATION_H

#include <QHash>
#include <QString>

namespace dview {

 
                                                                    
  
                                                                                                                    
  
                                                                                                                                                             
                              
  
                                                                
  
                                                                                                                                                     
                
  
  
class ExternalApplication
{
public:
    enum ExternalApplicationType { Url, Command };

    explicit ExternalApplication(QString name = QString(), QString url = QString(), ExternalApplicationType type = Url);
    ~ExternalApplication();

    void setName(QString name);
    QString getName() const;
    void setUrl(QString url);
    
    QString getUrl() const;
    
    
    
    
    
    
    
    
    
    QString getReplacedUrl(const QHash<QString,QString> &replacements) const;
    void setType(ExternalApplicationType type);
    
    ExternalApplicationType getType() const;

    
    
    
    
    
    
    
    
    
    
    bool launch(const QHash<QString, QString> &replacements = QHash<QString, QString>()) const;

private:
    QString m_name;
    QString m_url;
    ExternalApplicationType m_type;

};

}

#endif 
