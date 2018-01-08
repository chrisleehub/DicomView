#include "localdatabasevoilutdal.h"

#include "dicommask.h"
#include "image.h"

#include <QDataStream>
#include <QSqlQuery>
#include <QVariant>

namespace dview {

namespace {


QByteArray getByteArray(const VoiLut &voiLut)
{
    QByteArray byteArray;
    QDataStream stream(&byteArray, QIODevice::WriteOnly);
    stream.setVersion(QDataStream::Qt_5_3);
    stream << voiLut.getLut();
    return byteArray;
}


VoiLut getVoiLut(const QByteArray &byteArray)
{
    QDataStream stream(byteArray);
    stream.setVersion(QDataStream::Qt_5_3);
    TransferFunction voiLut;
    stream >> voiLut;
    return voiLut;
}


void prepareQueryWithMask(QSqlQuery &query, const DicomMask &mask, const QString &sqlCommand)
{
    if (!mask.getSOPInstanceUID().isEmpty())
    {
        QString where(" WHERE ImageInstanceUID = :imageInstanceUID");
        if (!mask.getImageNumber().isEmpty())
        {
            where += " AND ImageFrameNumber = :imageFrameNumber";
        }

        query.prepare(sqlCommand + where);

        query.bindValue(":imageInstanceUID", mask.getSOPInstanceUID());
        if (!mask.getImageNumber().isEmpty())
        {
            query.bindValue(":imageFrameNumber", mask.getImageNumber());
        }
    }
    else if (!mask.getSeriesInstanceUID().isEmpty())
    {
        query.prepare(sqlCommand + " WHERE ImageInstanceUID IN (SELECT SOPInstanceUID FROM Image WHERE SeriesInstanceUID = :seriesInstanceUID)");
        query.bindValue(":seriesInstanceUID", mask.getSeriesInstanceUID());
    }
    else if (!mask.getStudyInstanceUID().isEmpty())
    {
        query.prepare(sqlCommand + " WHERE ImageInstanceUID IN (SELECT SOPInstanceUID FROM Image WHERE StudyInstanceUID = :studyInstanceUID)");
        query.bindValue(":studyInstanceUID", mask.getStudyInstanceUID());
    }
    else
    {
        query.prepare(sqlCommand);
    }
}

}

LocalDatabaseVoiLutDAL::LocalDatabaseVoiLutDAL(DatabaseConnection &databaseConnection)
    : LocalDatabaseBaseDAL(databaseConnection)
{
}

bool LocalDatabaseVoiLutDAL::insert(const VoiLut &voiLut, const Image *image)
{
    QSqlQuery query = getNewQuery();
    query.prepare("INSERT INTO VoiLut (Lut, ImageInstanceUID, ImageFrameNumber) VALUES (:lut, :imageInstanceUID, :imageFrameNumber)");
    QByteArray blob = getByteArray(voiLut);
    query.bindValue(":lut", blob);
    query.bindValue(":imageInstanceUID", image->getSOPInstanceUID());
    query.bindValue(":imageFrameNumber", image->getFrameNumber());
    return executeQueryAndLogError(query);
}

bool LocalDatabaseVoiLutDAL::del(const DicomMask &mask)
{
    QSqlQuery query = getNewQuery();
    prepareQueryWithMask(query, mask, "DELETE FROM VoiLut");
    return executeQueryAndLogError(query);
}

QList<VoiLut> LocalDatabaseVoiLutDAL::query(const DicomMask &mask)
{
    QSqlQuery query = getNewQuery();
    prepareQueryWithMask(query, mask, "SELECT Lut, ImageInstanceUID, ImageFrameNumber FROM VoiLut");
    QList<VoiLut> voiLutList;

    if (executeQueryAndLogError(query))
    {
        while (query.next())
        {
            voiLutList.append(getVoiLut(query.value("Lut").toByteArray()));
        }
    }

    return voiLutList;
}

} 
