#ifndef DVIEWSETTINGS_H
#define DVIEWSETTINGS_H

#include "settingsinterface.h"

#include <QSettings>
#include <QMap>


class QString;
class QTreeWidget;
class QSplitter;

namespace dview {

 
                                      
                                                                                        
                                                                                                    
                                                                                                
                                                                                                   
                                                                                                     
   
class Settings : public SettingsInterface {
public:
    enum AccessLevel { UserLevel, SystemLevel };
    enum PropertiesFlag { None = 0x0, Parseable = 0x1 };
    Q_DECLARE_FLAGS(Properties, PropertiesFlag)

    Settings();
    virtual ~Settings();

    
    
    virtual QVariant getValue(const QString &key) const;

    
    virtual void setValue(const QString &key, const QVariant &value);

    
    virtual bool contains(const QString &key) const;

    
    virtual void remove(const QString &key);

    
    
    QStringList getValueAsQStringList(const QString &key, const QString &separator = ";") const;
    
    

    
    
    typedef QMap<QString, QVariant> SettingsListItemType;
    typedef QList<SettingsListItemType> SettingListType;

    

    
    SettingsListItemType getListItem(const QString &key, int index);

    
    SettingListType getList(const QString &key);

    

    
    void addListItem(const QString &key, const SettingsListItemType &item);

    
    void setListItem(int index, const QString &key, const SettingsListItemType &item);

    
    void removeListItem(const QString &key, int index);

    
    
    
    void setList(const QString &key, const SettingListType &list);

    

    
    
    
    
    void saveColumnsWidths(const QString &key, QTreeWidget *treeWidget);
    void restoreColumnsWidths(const QString &key, QTreeWidget *treeWidget);

    
    void saveGeometry(const QString &key, QWidget *widget);
    void restoreGeometry(const QString &key, QWidget *widget);
    void saveGeometry(const QString &key, QSplitter *splitter);
    void restoreGeometry(const QString &key, QSplitter *splitter);

private:
    
    
    SettingsListItemType fillSettingsListItemFromKeysList(const QStringList &keysList, QSettings *qsettings);

    
    
    void dumpSettingsListItem(const SettingsListItemType &item, QSettings *qsettings);

    
    
    QSettings* getSettingsObject(const QString &key);

private:
    
    QMap<int, QSettings*> m_qsettingsObjectsMap;
};
} 
Q_DECLARE_OPERATORS_FOR_FLAGS(dview::Settings::Properties)

#endif
