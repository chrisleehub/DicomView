#include "hangingprotocolfiller.h"

#include "hangingprotocol.h"
#include "hangingprotocolimageset.h"
#include "hangingprotocolmask.h"
#include "image.h"
#include "logging.h"
#include "patient.h"
#include "study.h"

namespace dview {

namespace {


Image* getImageByIndexInStudyModality(const Study *study, int index, const QStringList &hangingProtocolModalities)
{
    QList<Image*> allImagesInStudy;

    

    foreach (Series *series, study->getSeries())
    {
        if (hangingProtocolModalities.contains(series->getModality()))
        {
            allImagesInStudy.append(series->getImages());
        }
    }

    if (index < allImagesInStudy.size())
    {
        return allImagesInStudy.at(index);
    }
    else
    {
        return 0;
    }
}


bool isValidImage(Image *image, const HangingProtocolImageSet *imageSet)
{
    if (!image)
    {
        DEBUG_LOG("La imatge passada és NUL·LA! Retornem fals.");
        return false;
    }

    return imageSet->getRestrictionExpressions().first().test(image);
}


void fillImageSetWithImageNumberInStudyModality(HangingProtocolImageSet *imageSet, const Study *currentStudy)
{
    QStringList modalities = imageSet->getHangingProtocol()->getHangingProtocolMask()->getProtocolList();
    Image *image = getImageByIndexInStudyModality(currentStudy, imageSet->getImageNumberInStudyModality(), modalities);

    if (isValidImage(image, imageSet))
    {
        Series *selectedSeries = image->getParentSeries();
        imageSet->setImageToDisplay(selectedSeries->getImages().indexOf(image));
        imageSet->addSeriesToDisplay(selectedSeries);
    }
    else
    {
        
        
        imageSet->setImageToDisplay(0);
    }
}


QList<Study*> getPriorStudies(const Study *currentStudy, const QList<Study*> &priorStudies, const QStringList &modalities)
{
    QList<Study*> studies = Study::sortStudies(priorStudies, Study::RecentStudiesFirst);
    QSet<QString> wantedModalities = modalities.toSet();
    QMutableListIterator<Study*> it(studies);

    while (it.hasNext())
    {
        Study *study = it.next();

        if (study->getDateTime() >= currentStudy->getDateTime() || study->getModalities().toSet().intersect(wantedModalities).isEmpty())
        {
            it.remove();
        }
    }

    return studies;
}


Study* getCurrentOrPriorStudy(const HangingProtocolImageSet *imageSet, Study *currentStudy, const QList<Study*> &allPriorStudies)
{
    if (imageSet->getAbstractPriorValue() == 0)
    {
        return currentStudy;
    }

    QList<Study*> priorStudies = getPriorStudies(currentStudy, allPriorStudies, imageSet->getHangingProtocol()->getHangingProtocolMask()->getProtocolList());

    if (!priorStudies.isEmpty())
    {
        if (imageSet->getAbstractPriorValue() == -1)
        {
            return priorStudies.last();
        }
        else if (imageSet->getAbstractPriorValue() <= priorStudies.size())
        {
            return priorStudies[imageSet->getAbstractPriorValue() - 1];
        }
    }

    return 0;
}


bool isModalityCompatible(const HangingProtocol *protocol, const QString &modality)
{
    return protocol->getHangingProtocolMask()->getProtocolList().contains(modality);
}

}

void HangingProtocolFiller::fill(HangingProtocol *hangingProtocol, Study *currentStudy, const QList<Study*> &priorStudies)
{
    m_usedSeries.clear();

    foreach (HangingProtocolImageSet *imageSet, hangingProtocol->getImageSets())
    {
        fillImageSet(imageSet, currentStudy, priorStudies);
    }
}

void HangingProtocolFiller::fillImageSetWithStudy(HangingProtocolImageSet *imageSet, const Study *study)
{
    m_usedSeries.clear();
    findUsedSeries(imageSet->getHangingProtocol());
    fillImageSetWithStudyPrivate(imageSet, study);
}

void HangingProtocolFiller::fillImageSet(HangingProtocolImageSet *imageSet, Study *currentStudy, const QList<Study*> &priorStudies)
{
    
    
    if (imageSet->getImageNumberInStudyModality() != -1)
    {
        
        fillImageSetWithImageNumberInStudyModality(imageSet, currentStudy);
        return;
    }

    Study *study = getCurrentOrPriorStudy(imageSet, currentStudy, priorStudies);

    if (!study)
    {
        return;
    }

    fillImageSetWithStudyPrivate(imageSet, study);
}

void HangingProtocolFiller::fillImageSetWithStudyPrivate(HangingProtocolImageSet *imageSet, const Study *study)
{
    Q_ASSERT((imageSet->getType() == HangingProtocolImageSet::Type::Fusion && imageSet->getNumberOfRestrictionExpressions() >= 2) ||
             imageSet->getNumberOfRestrictionExpressions() == 1);

    foreach (Series *series, study->getSeries())
    {
        fillImageSetWithSeries(imageSet, series);

        if (imageSet->getNumberOfSeriesToDisplay() == imageSet->getNumberOfRestrictionExpressions())
        {
            return; 
        }
    }

    
    
    Q_ASSERT(imageSet->getNumberOfSeriesToDisplay() < imageSet->getNumberOfRestrictionExpressions());

    if (imageSet->getType() == HangingProtocolImageSet::Type::Fusion && imageSet->getNumberOfSeriesToDisplay() > 0)
    {
        imageSet->clearSeriesToDisplay();
        m_usedSeries.clear();
        findUsedSeries(imageSet->getHangingProtocol());
    }
}

void HangingProtocolFiller::fillImageSetWithSeries(HangingProtocolImageSet *imageSet, Series *series)
{
    if (imageSet->getHangingProtocol()->getAllDifferent() && m_usedSeries.contains(series))
    {
        return;
    }

    if (!isModalityCompatible(imageSet->getHangingProtocol(), series->getModality()))
    {
        return;
    }

    int numberOffilledSeries = imageSet->getNumberOfSeriesToDisplay();
    auto nextExpression = imageSet->getRestrictionExpressions()[numberOffilledSeries];

    switch (imageSet->getType())
    {
        case HangingProtocolImageSet::Type::Series:
            if (!nextExpression.test(series))
            {
                return;
            }
            break;

        case HangingProtocolImageSet::Type::Image:
            {
                bool found = false;

                for (int i = 0; i < series->getNumberOfImages() && !found; i++)
                {
                    Image *image = series->getImageByIndex(i);

                    if (nextExpression.test(image))
                    {
                        found = true;
                        imageSet->setImageToDisplay(i);
                    }
                }

                if (!found)
                {
                    return;
                }
            }
            break;

        case HangingProtocolImageSet::Type::Fusion:
            if (!nextExpression.test(series))
            {
                return;
            }
            break;
    }

    
    imageSet->addSeriesToDisplay(series);
    m_usedSeries << series;
}

void HangingProtocolFiller::findUsedSeries(HangingProtocol *hangingProtocol)
{
    foreach (HangingProtocolImageSet *imageSet, hangingProtocol->getImageSets())
    {
        const QVector<Series*> seriesVector = imageSet->getSeriesToDisplay();

        foreach (Series *series, seriesVector)
        {
            m_usedSeries << series;
        }
    }
}

} 
