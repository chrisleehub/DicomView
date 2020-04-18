#ifndef UPGRADEDATABASEREVISIONCOMMANDS_H
#define UPGRADEDATABASEREVISIONCOMMANDS_H

#include <QStringList>

namespace dview {

 
                                                                                                                      
   
class UpgradeDatabaseRevisionCommands
{
public:
    
    void setUpgradeToDatabaseRevision(int databaseRevision);
    int getUpgradeToDatabaseRevision() const;

    
    void setSqlUpgradeCommands(const QStringList &upgradeCommands);
    QStringList getSqlUpgradeCommands() const;

    
    bool operator==(const UpgradeDatabaseRevisionCommands &upgradeDatabaseRevisionToCompare);

private:

    int m_upgradeToDatabaseRevision;
    QStringList m_sqlUpgradeCommands;
};

}
#endif 
