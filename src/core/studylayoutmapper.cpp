// note: reviewed
﻿#include "studylayoutmapper.h"

#include "optimalviewersgridestimator.h"
#include "viewerslayout.h"
#include "patient.h"
#include "volume.h"
#include "changesliceqviewercommand.h"
#include "logging.h"
#include "q2dviewerwidget.h"

namespace dview {

StudyLayoutMapper::StudyLayoutMapper()
{
}

StudyLayoutMapper::~StudyLayoutMapper()
{
}

void StudyLayoutMapper::applyConfig(const StudyLayoutConfig &config, ViewersLayout *layout, Study *study, const QRectF &geometry)
{
    applyConfig(config, layout, study, geometry, -1, -1);
}

QPair<int, int> StudyLayoutMapper::getOptimalViewersGrid(const StudyLayoutConfig &config, const QList<QPair<Volume *, int> > &candidateImages)
{
    
    
    
    if (config.getMaximumNumberOfViewers() == 1)
    {
        return QPair<int, int>(1, 1);
    }
    else
    {
        int numberOfMinimumViewersRequired = candidateImages.count();

        
        int maxNumbersOfViewersByConfig = config.getMaximumNumberOfViewers();
        if (maxNumbersOfViewersByConfig > 0)
        {
            if (maxNumbersOfViewersByConfig < numberOfMinimumViewersRequired)
            {
                numberOfMinimumViewersRequired = maxNumbersOfViewersByConfig;
            }
        }
        
        OptimalViewersGridEstimator gridEstimator;
        QPair<int, int> grid = gridEstimator.getOptimalGrid(numberOfMinimumViewersRequired);

        return grid;
    }
}

void StudyLayoutMapper::applyConfig(const StudyLayoutConfig &config, ViewersLayout *layout, Study *study, const QRectF &geometry, int rows, int columns)
{
    if (!layout || !study)
    {
        return;
    }

    
    QString configModality = config.getModality();
    QList<Study*> matchingStudies;
    if (configModality.isEmpty() || study->getModalities().contains(configModality))
    {
        
        matchingStudies << study;
    }
    
    if (matchingStudies.isEmpty())
    {
        return;
    }

    
    layout->cleanUp(geometry);
    
    
    QList<QPair<Volume*, int> > candidateImages = getImagesToPlace(config, matchingStudies);

    if (rows < 1 || columns < 1)
    {
        QPair<int, int> grid = getOptimalViewersGrid(config, candidateImages);
        
        rows = grid.first;
        columns = grid.second;
    }
    layout->setGridInArea(rows, columns, geometry);
    
    placeImagesInCurrentLayout(candidateImages, config.getUnfoldDirection(), layout, rows, columns, geometry);
    
    layout->setSelectedViewer(layout->getViewersInsideGeometry(geometry).at(0));
}

QList<QPair<Volume*, int> > StudyLayoutMapper::getImagesToPlace(const StudyLayoutConfig &config, const QList<Study*> &matchingStudies)
{
    QList<StudyLayoutConfig::ExclusionCriteriaType> exclusionCriteria = config.getExclusionCriteria();
    QList<QPair<Volume*, int> > candidateImages;
    
    foreach (Study *study, matchingStudies)
    {
        foreach (Series *series, study->getViewableSeries())
        {
            bool matchesExclusionCriteria = false;
            if (!exclusionCriteria.isEmpty())
            {
                foreach (StudyLayoutConfig::ExclusionCriteriaType criteria, exclusionCriteria)
                {
                    switch (criteria)
                    {
                        case StudyLayoutConfig::Localizer:
                            if (series->isCTLocalizer())
                            {
                                matchesExclusionCriteria = true;
                            }
                            break;

                        case StudyLayoutConfig::Survey:
                            if (series->isMRSurvey())
                            {
                                matchesExclusionCriteria = true;
                            }
                            break;

                        case StudyLayoutConfig::CTAttenuationCorrection:
                            if (series->isCTAttenuationCorrection())
                            {
                                matchesExclusionCriteria = true;
                            }
                            break;
                    }
                }
            }
                        
            if (!matchesExclusionCriteria)
            {
                for (int i = 0; i < series->getNumberOfVolumes(); ++i)
                {
                    Volume *currentVolume = series->getVolumesList().at(i);
                    if (config.getUnfoldType() == StudyLayoutConfig::UnfoldImages)
                    {
                        
                        for (int slice = 0; slice < currentVolume->getNumberOfSlicesPerPhase(); ++slice)
                        {
                            candidateImages << QPair<Volume*, int>(currentVolume, slice);
                        }
                    }
                    else
                    {
                        
                        candidateImages << QPair<Volume*, int>(currentVolume, 0);
                    }
                }
            }
        }
    }

    return candidateImages;
}

void StudyLayoutMapper::placeImagesInCurrentLayout(const QList<QPair<Volume*, int> > &volumesToPlace, StudyLayoutConfig::UnfoldDirectionType unfoldDirection,
                                                   ViewersLayout *layout, int rows, int columns, const QRectF &geometry)
{
    int numberOfVolumesToPlace = volumesToPlace.count();

    
    if (numberOfVolumesToPlace > rows * columns)
    {
        DEBUG_LOG(QString("No hi ha suficients visors pel nombre passat de volums/imatges. #Volums/imatges: %1. Files: %2, Columnes: %3. "
            "Limitem el nombre de volums a col·locar a files * columnes = %4").arg(numberOfVolumesToPlace).arg(rows).arg(columns).arg(rows * columns));
        
        numberOfVolumesToPlace = rows * columns;
    }
    
    int numberOfPlacedVolumes = 0;

    QList<Q2DViewerWidget*> viewerWidgetList = layout->getViewersInsideGeometry(geometry);
    if (unfoldDirection == StudyLayoutConfig::LeftToRightFirst)
    {
        for (int i = 0; i < rows; ++i)
        {
            for (int j = 0; j < columns; ++j)
            {
                if (numberOfPlacedVolumes < numberOfVolumesToPlace)
                {
                    Q2DViewer *viewer = viewerWidgetList[i * columns + j]->getViewer();
                    Volume * volume = volumesToPlace.at(numberOfPlacedVolumes).first;
                    ChangeSliceQViewerCommand *command = new ChangeSliceQViewerCommand(viewer, volumesToPlace.at(numberOfPlacedVolumes).second);
                    viewer->setInputAsynchronously(volume, command);
                    ++numberOfPlacedVolumes;
                }
            }
        }
    }
    else if (unfoldDirection == StudyLayoutConfig::TopToBottomFirst)
    {
        for (int i = 0; i < columns; ++i)
        {
            for (int j = 0; j < rows; ++j)
            {
                if (numberOfPlacedVolumes < numberOfVolumesToPlace)
                {
                    Q2DViewer *viewer = viewerWidgetList[j * columns + i]->getViewer();
                    Volume * volume = volumesToPlace.at(numberOfPlacedVolumes).first;
                    ChangeSliceQViewerCommand *command = new ChangeSliceQViewerCommand(viewer, volumesToPlace.at(numberOfPlacedVolumes).second);
                    viewer->setInputAsynchronously(volume, command);
                    ++numberOfPlacedVolumes;
                }
            }
        }
    }
}

} 
