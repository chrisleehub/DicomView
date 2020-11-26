#ifndef UPGRADEDATABASEXMLPARSER_H
#define UPGRADEDATABASEXMLPARSER_H

#include <QMap>
#include <QString>

class QXmlStreamReader;

namespace dview {

 
                                                                                                                                             
   

class UpgradeDatabaseRevisionCommands;

class UpgradeDatabaseXMLParser
{
public:

    UpgradeDatabaseXMLParser(const QString &xmlData);

    
    UpgradeDatabaseRevisionCommands getUpgradeDatabaseRevisionCommands(int fromDatabaseRevision) const;

    
    int getMinimumDatabaseRevisionRequiredToUpgrade() const;

private:

    
    UpgradeDatabaseRevisionCommands parseUpgradeDatabaseTag(QXmlStreamReader *reader, int fromDatabaseRevision) const;

    
    QStringList parseUpgradeDatabaseToRevisionChildrenTags(QXmlStreamReader *reader) const;

    
    UpgradeDatabaseRevisionCommands fromQMapToUpgradeDatabaseRevisionCommands(QMap<int, QStringList> m_sqlUpgradeCommandsGroupedByDatabaseRevision) const;

    QXmlStreamReader* getXmlReader() const;
    QString m_xmlData;
};

}

#endif 
