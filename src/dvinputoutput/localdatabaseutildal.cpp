#include "localdatabaseutildal.h"

#include <QSqlQuery>
#include <QVariant>

namespace dview {

LocalDatabaseUtilDAL::LocalDatabaseUtilDAL(DatabaseConnection &databaseConnection)
 : LocalDatabaseBaseDAL(databaseConnection)
{
}

bool LocalDatabaseUtilDAL::compact()
{
    QSqlQuery query = getNewQuery();
    query.prepare("VACUUM");
    return executeQueryAndLogError(query);
}

int LocalDatabaseUtilDAL::getDatabaseRevision()
{
    QSqlQuery query = getNewQuery();
    query.prepare("SELECT Revision FROM DatabaseRevision");

    if (executeQueryAndLogError(query) && query.next())
    {
        return query.value(0).toInt();
    }
    else
    {
        return -1;
    }
}

bool LocalDatabaseUtilDAL::updateDatabaseRevision(int databaseRevision)
{
    QSqlQuery query = getNewQuery();
    query.prepare("UPDATE DatabaseRevision SET Revision = :revision");
    query.bindValue(":revision", QString::number(databaseRevision));
    return executeQueryAndLogError(query);
}

}
