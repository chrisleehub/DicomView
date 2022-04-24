#include "localdatabasepatientdal.h"

#include "dicommask.h"
#include "patient.h"

#include <QSqlQuery>
#include <QVariant>

namespace dview {

namespace {


void bindValues(QSqlQuery &query, const Patient *patient)
{
    query.bindValue(":dicomPatientId", patient->getID());
    query.bindValue(":name", patient->getFullName());
    query.bindValue(":birthDate", patient->getBirthDate().toString("yyyyMMdd"));
    query.bindValue(":sex", patient->getSex());
}


void prepareQueryWithMask(QSqlQuery &query, const DicomMask &mask, const QString &sqlCommand)
{
    if (mask.getPatientID().isEmpty())
    {
        query.prepare(sqlCommand);
    }
    else
    {
        query.prepare(sqlCommand + " WHERE DICOMPatientId = :dicomPatientId");
        query.bindValue(":dicomPatientId", mask.getPatientID());
    }
}


}

LocalDatabasePatientDAL::LocalDatabasePatientDAL(DatabaseConnection &databaseConnection)
 : LocalDatabaseBaseDAL(databaseConnection)
{
}

bool LocalDatabasePatientDAL::insert(Patient *patient)
{
    QSqlQuery query = getNewQuery();
    query.prepare("INSERT INTO Patient (DICOMPatientId, Name, BirthDate, Sex) VALUES (:dicomPatientId, :name, :birthDate, :sex)");
    bindValues(query, patient);

    if (executeQueryAndLogError(query))
    {
        patient->setDatabaseID(query.lastInsertId().toLongLong());
        return true;
    }
    else
    {
        return false;
    }
}

bool LocalDatabasePatientDAL::update(const Patient *patient)
{
    QSqlQuery query = getNewQuery();
    query.prepare("UPDATE Patient SET DICOMPatientId = :dicomPatientId, Name = :name, BirthDate = :birthDate, Sex = :sex WHERE ID = :id");
    bindValues(query, patient);
    query.bindValue(":id", patient->getDatabaseID());
    return executeQueryAndLogError(query);
}

bool LocalDatabasePatientDAL::del(qlonglong patientID)
{
    QSqlQuery query = getNewQuery();
    query.prepare("DELETE FROM Patient WHERE ID = :id");
    query.bindValue(":id", patientID);
    return executeQueryAndLogError(query);
}

QList<Patient*> LocalDatabasePatientDAL::query(const DicomMask &mask)
{
    QSqlQuery query = getNewQuery();
    prepareQueryWithMask(query, mask, "SELECT ID, DICOMPatientId, Name, Birthdate, Sex FROM Patient");
    QList<Patient*> patientList;

    if (executeQueryAndLogError(query))
    {
        while (query.next())
        {
            Patient *patient = new Patient();
            patient->setDatabaseID(query.value("ID").toLongLong());
            patient->setID(query.value("DICOMPatientId").toString());
            patient->setFullName(convertToQString(query.value("Name")));
            patient->setBirthDate(query.value("BirthDate").toString());
            patient->setSex(query.value("Sex").toString());
            patientList.append(patient);
        }
    }

    return patientList;
}

}
