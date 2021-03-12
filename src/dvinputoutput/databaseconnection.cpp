#include "databaseconnection.h"

#include "localdatabasemanager.h"
#include "logging.h"

#include <QSqlDatabase>
#include <QSqlError>

namespace dview {

DatabaseConnection::DatabaseConnection()
{
    static QAtomicInt connectionNumber = 0;

    m_databasePath = LocalDatabaseManager::getDatabaseFilePath();
    m_connectionName = QString("DicomViewer%1").arg(connectionNumber++);
}

DatabaseConnection::~DatabaseConnection()
{
    
    close();
}

void DatabaseConnection::setDatabasePath(const QString &path)
{
    m_databasePath = path;
}

QSqlDatabase DatabaseConnection::getConnection()
{
    if (!isConnected())
    {
        open();
    }

    return QSqlDatabase::database(m_connectionName);
}

QSqlError DatabaseConnection::getLastError()
{
    return getConnection().lastError();
}

QString DatabaseConnection::getLastErrorMessage()
{
    return getLastError().text();
}

void DatabaseConnection::beginTransaction()
{
    getConnection().transaction();
}

void DatabaseConnection::commitTransaction()
{
    getConnection().commit();
}

void DatabaseConnection::rollbackTransaction()
{
    getConnection().rollback();
    INFO_LOG("Transaction in the database rolled back.");
}

void DatabaseConnection::open()
{
    if (isConnected())
    {
        return;
    }

    QSqlDatabase database = QSqlDatabase::addDatabase("QSQLITE", m_connectionName);
    database.setDatabaseName(m_databasePath);
    database.setConnectOptions("QSQLITE_BUSY_TIMEOUT=20000");

    if (!database.open())
    {
        ERROR_LOG(database.lastError().text());
    }
}

void DatabaseConnection::close()
{
    if (isConnected())
    {
        QSqlDatabase::removeDatabase(m_connectionName);
    }
}

bool DatabaseConnection::isConnected()
{
    return QSqlDatabase::database(m_connectionName).isOpen();
}

}
