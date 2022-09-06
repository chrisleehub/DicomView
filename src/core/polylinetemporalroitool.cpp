#include "polylinetemporalroitool.h"
#include "polylinetemporalroitooldata.h"
#include "q2dviewer.h"
#include "logging.h"
#include "drawerpolygon.h"
#include "drawer.h"
#include "mathtools.h"

#include <vtkPoints.h>
#include <vtkLine.h>

namespace dview {

PolylineTemporalROITool::PolylineTemporalROITool(QViewer *viewer, QObject *parent)
 : PolylineROITool(viewer, parent)
{
    m_toolName = "PolylineTemporalROITool";
    m_hasSharedData = false;
    m_hasPersistentData = true;

    m_myData = new PolylineTemporalROIToolData;

    connect(this, SIGNAL(finished()), this, SLOT(start()));
}

PolylineTemporalROITool::~PolylineTemporalROITool()
{
}

ToolData *PolylineTemporalROITool::getToolData() const
{
    return m_myData;
}

void PolylineTemporalROITool::setToolData(ToolData *data)
{
    
    if (m_myData != data)
    {
        
        m_toolData = data;
        m_myData = qobject_cast<PolylineTemporalROIToolData*>(data);
    }
}

void PolylineTemporalROITool::start()
{
    DEBUG_LOG("Start PolylineTemporalROI");
    double bounds[6];
    m_roiPolygon->getBounds(bounds);
    this->computeTemporalMean();
}

double PolylineTemporalROITool::computeTemporalMean()
{
    if (!m_myData->temporalImageHasBeenDefined())
    {
        return 0.0;
    }

    int temporalSize = m_myData->getTemporalSize(0);
    QVector<double> mean (temporalSize);
    QVector<double> aux (temporalSize);
    int i, j;
    for (i = 0; i < temporalSize; i++)
    {
        mean[i] = 0.0;
    }

    int subId;
    int initialPosition;
    int endPosition;
    double intersectPoint[3];
    double *firstIntersection;
    double *secondIntersection;
    double pcoords[3];
    double t;
    double p0[3];
    double p1[3];
    int numberOfVoxels = 0;
    QList<double*> intersectionList;
    QList<int> indexList;
    vtkPoints *auxPoints;
    double rayP1[3];
    double rayP2[3];
    double verticalLimit;
    int currentView = m_2DViewer->getView();

    
    int numberOfSegments = m_roiPolygon->getNumberOfPoints() - 1;

    
    QVector<vtkLine*> segments;

    
    for (i = 0; i < numberOfSegments; i++)
    {
        vtkLine *line = vtkLine::New();
        line->GetPointIds()->SetNumberOfIds(2);
        line->GetPoints()->SetNumberOfPoints(2);

        const double *p1 = m_roiPolygon->getVertix(i);
        const double *p2 = m_roiPolygon->getVertix(i + 1);

        line->GetPoints()->InsertPoint(0, p1);
        line->GetPoints()->InsertPoint(1, p2);

        segments << line;
    }

    double bounds[6];
    m_roiPolygon->getBounds(bounds);
    double *spacing = m_2DViewer->getMainInput()->getSpacing();

    int rayPointIndex;
    int intersectionIndex;
    switch (currentView)
    {
        case OrthogonalPlane::XYPlane:
            
            rayP1[0] = bounds[0];
            
            rayP1[1] = bounds[2];
            
            rayP1[2] = bounds[4];
            
            rayP2[0] = bounds[1];
            
            rayP2[1] = bounds[2];
            
            rayP2[2] = bounds[4];

            rayPointIndex = 1;
            intersectionIndex = 0;
            verticalLimit = bounds[3];
            break;

        case OrthogonalPlane::YZPlane:
            
            rayP1[0] = bounds[0];
            
            rayP1[1] = bounds[2];
            
            rayP1[2] = bounds[4];
            
            rayP2[0] = bounds[0];
            
            rayP2[1] = bounds[2];
            
            rayP2[2] = bounds[5];

            rayPointIndex = 1;
            intersectionIndex = 2;
            verticalLimit = bounds[3];
            break;

        case OrthogonalPlane::XZPlane:
            
            rayP1[0] = bounds[0];
            
            rayP1[1] = bounds[2];
            
            rayP1[2] = bounds[4];
            
            rayP2[0] = bounds[1];
            
            rayP2[1] = bounds[2];
            
            rayP2[2] = bounds[4];

            rayPointIndex = 2;
            intersectionIndex = 0;
            verticalLimit = bounds[5];
            break;
    }

    while (rayP1[rayPointIndex] <= verticalLimit)
    {
        intersectionList.clear();
        indexList.clear();
        for (i = 0; i < numberOfSegments; i++)
        {
            auxPoints = segments[i]->GetPoints();
            auxPoints->GetPoint(0, p0);
            auxPoints->GetPoint(1, p1);
            if ((rayP1[rayPointIndex] <= p0[rayPointIndex] && rayP1[rayPointIndex] >= p1[rayPointIndex])
                || (rayP1[rayPointIndex] >= p0[rayPointIndex] && rayP1[rayPointIndex] <= p1[rayPointIndex]))
            {
                indexList << i;
            }
        }
        
        foreach (int segment, indexList)
        {
            if (segments[segment]->IntersectWithLine(rayP1, rayP2, 0.0001, t, intersectPoint, pcoords, subId) > 0)
            {
                double *findedPoint = new double[3];
                findedPoint[0] = intersectPoint[0];
                findedPoint[1] = intersectPoint[1];
                findedPoint[2] = intersectPoint[2];
                intersectionList.append (findedPoint);
            }
        }

        if (MathTools::isEven(intersectionList.count()))
        {
            int limit = intersectionList.count() / 2;
            for (i = 0; i < limit; i++)
            {
                initialPosition = i * 2;
                endPosition = initialPosition + 1;

                firstIntersection = intersectionList.at(initialPosition);
                secondIntersection = intersectionList.at(endPosition);

                

                
                if (firstIntersection[intersectionIndex] <= secondIntersection[intersectionIndex])
                {
                    while (firstIntersection[intersectionIndex] <= secondIntersection[intersectionIndex])
                    {
                        aux = this->getGraySerie(firstIntersection, temporalSize);
                        for (j = 0; j < temporalSize; j++)
                        {
                            mean[j] += aux[j];
                        }
                        numberOfVoxels++;
                        firstIntersection[intersectionIndex] += spacing[0];
                    }
                }
                
                else
                {
                    while (firstIntersection[intersectionIndex] >= secondIntersection[intersectionIndex])
                    {
                        aux = this->getGraySerie(firstIntersection, temporalSize);
                        for (j = 0; j < temporalSize; j++)
                        {
                            mean[j] += aux[j];
                        }
                        numberOfVoxels++;
                        firstIntersection[intersectionIndex] -= spacing[0];
                    }
                }
            }
        }
        else
        {
            DEBUG_LOG("EL NOMBRE D'INTERSECCIONS ENTRE EL RAIG I LA ROI Ã‰S IMPARELL!!");
        }

        
        rayP1[rayPointIndex] += spacing[1];
        rayP2[rayPointIndex] += spacing[1];

        while (!intersectionList.isEmpty())
        {
            double *intersection = intersectionList.takeFirst();
            delete[] intersection;
        }
    }

    

    for (j = 0; j < temporalSize; j++)
    {
        mean[j] /= numberOfVoxels;
        
    }

    this->m_myData->setMeanVector(mean);

    
    for (i = 0; i < numberOfSegments; i++)
    {
        segments[i]->Delete();
    }

    return 0.0;
}

QVector<double> PolylineTemporalROITool::getGraySerie(double *coords, int size)
{
    QVector<double> v(size);
    double *origin = m_2DViewer->getMainInput()->getOrigin();
    double *spacing = m_2DViewer->getMainInput()->getSpacing();
    int xIndex, yIndex, zIndex;
    m_2DViewer->getView().getXYZIndexes(xIndex, yIndex, zIndex);
    int ix = (int)((coords[xIndex] - origin[xIndex]) / spacing[xIndex]);
    int iy = (int)((coords[yIndex] - origin[yIndex]) / spacing[yIndex]);
    int iz = m_2DViewer->getCurrentSlice();

    for (int i = 0; i < size; i++)
    {
        v[i] = m_myData->getTemporalValue(i, ix, iy, iz);
    }
    return v;
}

}
