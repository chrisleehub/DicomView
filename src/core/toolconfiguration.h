#ifndef DVIEWTOOLCONFIGURATION_H
#define DVIEWTOOLCONFIGURATION_H

#include <QObject>

#include <QMap>
#include <QVariant>

namespace dview {

 
                                                                                                     
   
class ToolConfiguration : public QObject {
Q_OBJECT
public:
    ToolConfiguration(QObject *parent = 0);
    ~ToolConfiguration();

    
    void addAttribute(const QString &attributeName, const QVariant &value);

    
    void setValue(const QString &attributeName, const QVariant &value);

    
    QVariant getValue(const QString &attributeName);

    
    bool containsValue(const QString &attributeName);

private:
    
    QMap<QString, QVariant> attributeMap;
};

}

#endif
