#include "localdatabasedisplayshutterdal.h"

#include "dicommask.h"
#include "displayshutter.h"
#include "image.h"

#include <QSqlQuery>
#include <QVariant>

namespace dview {

namespace {


void prepareQueryWithMask(QSqlQuery &query, const DicomMask &mask, const QString &sqlCommand)
{
    if (!mask.getSOPInstanceUID().isEmpty() && !mask.getImageNumber().isEmpty())
    {
        query.prepare(sqlCommand + " WHERE ImageInstanceUID = :imageInstanceUID AND ImageFrameNumber = :imageFrameNumber");
    }
    else if (!mask.getSOPInstanceUID().isEmpty())
    {
        query.prepare(sqlCommand + " WHERE ImageInstanceUID = :imageInstanceUID");
    }
    else if (!mask.getSeriesInstanceUID().isEmpty())
    {
        query.prepare(sqlCommand + " WHERE ImageInstanceUID IN (SELECT SOPInstanceUID FROM Image WHERE SeriesInstanceUID = :seriesInstanceUID)");
    }
    else if (!mask.getStudyInstanceUID().isEmpty())
    {
        query.prepare(sqlCommand + " WHERE ImageInstanceUID IN (SELECT SOPInstanceUID FROM Image WHERE StudyInstanceUID = :studyInstanceUID)");
    }
    else
    {
        query.prepare(sqlCommand);
    }

    if (!mask.getSOPInstanceUID().isEmpty())
    {
        query.bindValue(":imageInstanceUID", mask.getSOPInstanceUID());
    }
    if (!mask.getImageNumber().isEmpty())
    {
        query.bindValue(":imageFrameNumber", mask.getImageNumber().toInt());
    }
    if (!mask.getSeriesInstanceUID().isEmpty())
    {
        query.bindValue(":seriesInstanceUID", mask.getSeriesInstanceUID());
    }
    if (!mask.getStudyInstanceUID().isEmpty())
    {
        query.bindValue(":studyInstanceUID", mask.getStudyInstanceUID());
    }
}


DisplayShutter getDisplayShutter(const QSqlQuery &query)
{
    DisplayShutter shutter;
    QString shape = query.value("Shape").toString();

    if (shape == "RECTANGULAR")
    {
        shutter.setShape(DisplayShutter::RectangularShape);
    }
    else if (shape == "CIRCULAR")
    {
        shutter.setShape(DisplayShutter::CircularShape);
    }
    else if (shape == "POLYGONAL")
    {
        shutter.setShape(DisplayShutter::PolygonalShape);
    }
    else
    {
        shutter.setShape(DisplayShutter::UndefinedShape);
    }

    shutter.setPoints(query.value("PointsList").toString());
    shutter.setShutterValue(query.value("ShutterValue").toUInt());

    return shutter;
}

}

LocalDatabaseDisplayShutterDAL::LocalDatabaseDisplayShutterDAL(DatabaseConnection &databaseConnection)
 : LocalDatabaseBaseDAL(databaseConnection)
{
}

bool LocalDatabaseDisplayShutterDAL::insert(const DisplayShutter &shutter, const Image *shuttersImage)
{
    QSqlQuery query = getNewQuery();
    query.prepare("INSERT INTO DisplayShutter (Shape, ShutterValue, PointsList, ImageInstanceUID, ImageFrameNumber) "
                  "VALUES (:shape, :shutterValue, :pointsList, :imageInstanceUID, :imageFrameNumber)");
    query.bindValue(":shape", shutter.getShapeAsDICOMString());
    query.bindValue(":shutterValue", shutter.getShutterValue());
    query.bindValue(":pointsList", shutter.getPointsAsString());
    query.bindValue(":imageInstanceUID", shuttersImage->getSOPInstanceUID());
    query.bindValue(":imageFrameNumber", shuttersImage->getFrameNumber());

    return executeQueryAndLogError(query);
}

bool LocalDatabaseDisplayShutterDAL::del(const DicomMask &mask)
{
    QSqlQuery query = getNewQuery();
    prepareQueryWithMask(query, mask, "DELETE FROM DisplayShutter");
    return executeQueryAndLogError(query);
}

QList<DisplayShutter> LocalDatabaseDisplayShutterDAL::query(const DicomMask &mask)
{
    QSqlQuery query = getNewQuery();
    prepareQueryWithMask(query, mask, "SELECT Shape, ShutterValue, PointsList FROM DisplayShutter");
    QList<DisplayShutter> shutterList;

    if (executeQueryAndLogError(query))
    {
        while (query.next())
        {
            shutterList << getDisplayShutter(query);
        }
    }

    return shutterList;
}

}
