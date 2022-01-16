#ifndef SETTINGSINTERFACE_H
#define SETTINGSINTERFACE_H

class QString;
class QVariant;

namespace dview {

 
                                                         
  
class SettingsInterface {

public:
    virtual ~SettingsInterface() {}

    
    virtual QVariant getValue(const QString &key) const = 0;

    
    virtual void setValue(const QString &key, const QVariant &value) = 0;

    
    virtual bool contains(const QString &key) const = 0;

    
    virtual void remove(const QString &key) = 0;

};

} 

#endif
