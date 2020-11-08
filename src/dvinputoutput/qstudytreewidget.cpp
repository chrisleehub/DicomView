#include "qstudytreewidget.h"

#include <QContextMenuEvent>

#include "logging.h"
#include "patient.h"
#include "study.h"
#include "series.h"
#include "image.h"
#include "dicommask.h"

namespace dview {

const QString QStudyTreeWidget::TypeTextForDummyExpandableItems("DUMMY_EXPANDABLE_ITEM");

QStudyTreeWidget::QStudyTreeWidget(QWidget *parent)
 : QWidget(parent)
{
    setupUi(this);

    m_studyTreeView->setColumnHidden(Type, true);
    m_studyTreeView->setColumnHidden(DICOMItemID, true);
    
    m_studyTreeView->setColumnHidden(Time, true);
    
    
    
    
    m_studyTreeView->header()->moveSection(PatientBirth, PatientAge);
    
    
    
    m_studyTreeView->header()->moveSection(Date + 1, 2);
    m_studyTreeView->header()->moveSection(Description + 2, 3);
    m_studyTreeView->header()->moveSection(Modality + 2, 4);

    
    m_iconOpenStudy = QIcon(":/images/icons/dicom-study.svg");
    m_iconCloseStudy = QIcon(":/images/icons/dicom-study-closed.svg");
    m_iconOpenSeries = QIcon(":/images/icons/dicom-series.svg");
    m_iconCloseSeries = QIcon(":/images/icons/dicom-series-closed.svg");
    m_iconDicomFile = QIcon(":/images/icons/dicom-document.svg");

    createConnections();

    m_studyTreeView->setSelectionMode(QAbstractItemView::ExtendedSelection);

    
    m_maximumExpandTreeItemsLevel = ImageLevel;

    initialize();

    m_useDICOMSourceToDiscriminateStudies = true;
}

void QStudyTreeWidget::setUseDICOMSourceToDiscriminateStudies(bool discrimateStudiesByDicomSource)
{
    m_useDICOMSourceToDiscriminateStudies = discrimateStudiesByDicomSource;
}

bool QStudyTreeWidget::getUseDICOMSourceToDiscriminateStudies()
{
    return m_useDICOMSourceToDiscriminateStudies;
}

void QStudyTreeWidget::createConnections()
{
    connect(m_studyTreeView, SIGNAL(itemActivated(QTreeWidgetItem*, int)), SLOT(doubleClicked(QTreeWidgetItem*, int)));
    connect(m_studyTreeView, SIGNAL(currentItemChanged(QTreeWidgetItem*, QTreeWidgetItem*)),
            SLOT (currentItemChanged (QTreeWidgetItem*, QTreeWidgetItem*)));
    connect(m_studyTreeView, SIGNAL(itemExpanded(QTreeWidgetItem*)), SLOT (itemExpanded(QTreeWidgetItem*)));
    connect(m_studyTreeView, SIGNAL(itemCollapsed(QTreeWidgetItem*)), SLOT (itemCollapsed(QTreeWidgetItem*)));
}

void QStudyTreeWidget::insertPatientList(QList<Patient*> patientList)
{
    QApplication::setOverrideCursor(QCursor(Qt::WaitCursor));

    foreach (Patient *patient, patientList)
    {
        insertPatient(patient);
    }

    QApplication::restoreOverrideCursor();
}

void QStudyTreeWidget::insertPatient(Patient *patient)
{
    if (patient->getNumberOfStudies() > 0)
    {
        m_studyTreeView->addTopLevelItems(fillPatient(patient));
        m_studyTreeView->clearSelection();

        
        m_addedPatients.append(patient);
    }
}

void QStudyTreeWidget::insertSeriesList(const QString &studyInstanceUID, QList<Series*> seriesList)
{
    QTreeWidgetItem *studyItem = getStudyQTreeWidgetItem(studyInstanceUID, seriesList.at(0)->getDICOMSource());
    if (!studyItem)
    {
        ERROR_LOG("No s'ha trobat l'estudi d'on s'han d'inserir les series.");
        return;
    }

    foreach (Series *series, seriesList)
    {
        studyItem->addChild(fillSeries(series));
        
        
        
        series->setParentStudy(getStudyByDICOMItemID(studyItem->text(DICOMItemID).toInt()));
    }
}

void QStudyTreeWidget::insertImageList(const QString &studyInstanceUID, const QString &seriesInstanceUID, QList<Image*> imageList)
{
    QTreeWidgetItem *seriesItem = getSeriesQTreeWidgetItem(studyInstanceUID, seriesInstanceUID, imageList.at(0)->getDICOMSource());

    if (!seriesItem)
    {
        ERROR_LOG("No s'ha trobat la serie d'on s'han d'inserir les imatges.");
        return;
    }

    foreach (Image *image, imageList)
    {
        m_addedImagesByDICOMItemID[m_nextDICOMItemIDOfImage] = image;
        
        
        
        image->setParentSeries(getSeriesByDICOMItemID(seriesItem->text(DICOMItemID).toInt()));

        QTreeWidgetItem *newImageItem = new QTreeWidgetItem();

        newImageItem->setText(DICOMItemID, QString::number(m_nextDICOMItemIDOfImage++));
        newImageItem->setIcon(ObjectName, m_iconDicomFile);
        
        newImageItem->setText(ObjectName, tr("File %1").arg(image->getInstanceNumber().rightJustified(4, ' ')));
        newImageItem->setText(UID, image->getSOPInstanceUID());
        newImageItem->setText(Type, "IMAGE");

        seriesItem->addChild(newImageItem);
    }
}

void QStudyTreeWidget::removeStudy(const QString &studyInstanceUIDToRemove, const DICOMSource &dicomSourceStudyToRemove)
{
    QTreeWidgetItem *studyItem = getStudyQTreeWidgetItem(studyInstanceUIDToRemove, dicomSourceStudyToRemove);

    if (studyItem)
    {
        delete studyItem;
    }

    m_studyTreeView->clearSelection();
    
}

void QStudyTreeWidget::removeSeries(const QString &studyInstanceUID, const QString &seriesInstanceUID, const DICOMSource &dicomSourceSeriesToRemove)
{
    QTreeWidgetItem *seriesItem = getSeriesQTreeWidgetItem(studyInstanceUID, seriesInstanceUID, dicomSourceSeriesToRemove);

    if (seriesItem)
    {
        if (seriesItem->parent()->childCount() == 1)
        {
            
            Study *studyToRemove = getStudyByDICOMItemID(seriesItem->parent()->text(DICOMItemID).toInt());
            removeStudy(studyToRemove->getInstanceUID(), studyToRemove->getDICOMSource());
        }
        else
        {
            delete seriesItem;
        }
    }

    m_studyTreeView->clearSelection();
}

QList<QPair<DicomMask, DICOMSource> > QStudyTreeWidget::getDicomMaskOfSelectedItems()
{
    QList<QPair<DicomMask, DICOMSource> > dicomMaskDICOMSourceList;

    foreach (QTreeWidgetItem *item, m_studyTreeView->selectedItems())
    {
        QPair<DicomMask, DICOMSource> qpairDicomMaskDICOMSource;
        bool ok;

        if (isItemStudy(item))
        {
            
            Study *selectedStudy = getStudyByDICOMItemID(item->text(DICOMItemID).toInt());

            qpairDicomMaskDICOMSource.first = DicomMask::fromStudy(selectedStudy, ok);
            qpairDicomMaskDICOMSource.second = selectedStudy->getDICOMSource();

            dicomMaskDICOMSourceList.append(qpairDicomMaskDICOMSource);
        }
        else if (isItemSeries(item))
        {
            
            if (!item->parent()->isSelected())
            {
                Series *selectedSeries = getSeriesByDICOMItemID(item->text(DICOMItemID).toInt());

                qpairDicomMaskDICOMSource.first = DicomMask::fromSeries(selectedSeries, ok);
                qpairDicomMaskDICOMSource.second = selectedSeries->getDICOMSource();

                dicomMaskDICOMSourceList.append(qpairDicomMaskDICOMSource);
            }
        }
        else if (isItemImage(item))
        {
            
            if (!item->parent()->isSelected() && !item->parent()->parent()->isSelected())
            {
                Image *selectedImage = getImageByDICOMItemID(item->text(DICOMItemID).toInt());

                qpairDicomMaskDICOMSource.first = DicomMask::fromImage(selectedImage, ok);
                qpairDicomMaskDICOMSource.second = selectedImage->getDICOMSource();

                dicomMaskDICOMSourceList.append(qpairDicomMaskDICOMSource);
            }
        }
    }

    return dicomMaskDICOMSourceList;
}

void QStudyTreeWidget::setSortByColumn(QStudyTreeWidget::ColumnIndex col, Qt::SortOrder sortOrder)
{
    m_studyTreeView->sortItems(col, sortOrder);
    m_studyTreeView->clearSelection();
}

QStudyTreeWidget::ColumnIndex QStudyTreeWidget::getSortColumn()
{
    return (QStudyTreeWidget::ColumnIndex) m_studyTreeView->header()->sortIndicatorSection();;
}

Qt::SortOrder QStudyTreeWidget::getSortOrderColumn()
{
    return (Qt::SortOrder) m_studyTreeView->header()->sortIndicatorOrder();
}

void QStudyTreeWidget::sort()
{
    m_studyTreeView->sortItems(m_studyTreeView->sortColumn(), m_studyTreeView->header()->sortIndicatorOrder());
}

Study* QStudyTreeWidget::getStudy(const QString &studyInstanceUID, const DICOMSource &dicomSourceOfStudy)
{
    QTreeWidgetItem *studyItem = getStudyQTreeWidgetItem(studyInstanceUID, dicomSourceOfStudy);
    Study *study = NULL;

    if (studyItem)
    {
        study = getStudyByDICOMItemID(studyItem->text(DICOMItemID).toInt());
    }

    return study;
}

Series* QStudyTreeWidget::getSeries(const QString &studyInstanceUID, const QString &seriesInstanceUID, const DICOMSource &dicomSourceOfSeries)
{
    QTreeWidgetItem *seriesItem = getSeriesQTreeWidgetItem(studyInstanceUID, seriesInstanceUID, dicomSourceOfSeries);
    Series *series = NULL;

    if (seriesItem)
    {
        series = getSeriesByDICOMItemID(seriesItem->text(DICOMItemID).toInt());
    }

    return series;
}

void QStudyTreeWidget::setContextMenu(QMenu *contextMenu)
{
    m_contextMenu = contextMenu;
}

void QStudyTreeWidget::contextMenuEvent(QContextMenuEvent *event)
{
    if (!m_studyTreeView->selectedItems().isEmpty())
    {
        m_contextMenu->exec(event->globalPos());
    }
}

QTreeWidget* QStudyTreeWidget::getQTreeWidget() const
{
    return m_studyTreeView;
}

void QStudyTreeWidget::setMaximumExpandTreeItemsLevel(QStudyTreeWidget::ItemTreeLevels maximumExpandTreeItemsLevel)
{
    m_maximumExpandTreeItemsLevel = maximumExpandTreeItemsLevel;
}

QStudyTreeWidget::ItemTreeLevels QStudyTreeWidget::getMaximumExpandTreeItemsLevel()
{
    return m_maximumExpandTreeItemsLevel;
}

void QStudyTreeWidget::setCurrentSeries(const QString &studyInstanceUID, const QString &seriesInstanceUID, const DICOMSource &dicomSource)
{
    QTreeWidgetItem *seriesItem = getSeriesQTreeWidgetItem(studyInstanceUID, seriesInstanceUID, dicomSource);

    if (!seriesItem)
    {
        return;
    }

    if (seriesItem->parent()->isExpanded())
    {
        
        m_studyTreeView->setCurrentItem (seriesItem);
    }
}

void QStudyTreeWidget::clear()
{
    m_studyTreeView->clear();

    qDeleteAll(m_addedImagesByDICOMItemID);
    qDeleteAll(m_adddSeriesByDICOMItemID);
    qDeleteAll(m_addedStudiesByDICOMItemID);
    qDeleteAll(m_addedPatients);

    m_addedPatients.clear();
    m_addedStudiesByDICOMItemID.clear();
    m_adddSeriesByDICOMItemID.clear();
    m_addedImagesByDICOMItemID.clear();

    initialize();
}

void QStudyTreeWidget::initialize()
{
    m_nextIDICOMItemIDOfStudy = 0;
    m_nextDICOMItemIDOfSeries = 0;
    m_nextDICOMItemIDOfImage = 0;

    m_qTreeWidgetItemHasBeenDoubleClicked = false;
    m_oldCurrentStudy = NULL;
    m_oldCurrentSeries = NULL;
}

QTreeWidgetItem* QStudyTreeWidget::getStudyQTreeWidgetItem(const QString &studyUID, const DICOMSource &studyDICOMSource)
{
    QList<QTreeWidgetItem*> qTreeWidgetItemsStudy(m_studyTreeView->findItems(studyUID, Qt::MatchExactly, UID));

    foreach(QTreeWidgetItem *studyItem, qTreeWidgetItemsStudy)
    {
        if (isItemStudy(studyItem) &&
            (getStudyByDICOMItemID(studyItem->text(DICOMItemID).toInt())->getDICOMSource() == studyDICOMSource || !m_useDICOMSourceToDiscriminateStudies))
        {
            return studyItem;
        }
    }

    return NULL;
}

QTreeWidgetItem* QStudyTreeWidget::getSeriesQTreeWidgetItem(const QString &studyInstanceUID, const QString &seriesInstanceUID, const DICOMSource &seriesDICOMSource)
{
    QTreeWidgetItem *studyItem = getStudyQTreeWidgetItem(studyInstanceUID, seriesDICOMSource);

    if (!studyItem)
    {
        return NULL;
    }

    for (int index = 0; index < studyItem->childCount(); index++)
    {
        if (studyItem->child(index)->text(UID) == seriesInstanceUID)
        {
            return studyItem->child(index);
        }
    }

    return NULL;
}

bool QStudyTreeWidget::isItemStudy(QTreeWidgetItem *item)
{
    return item->text(Type) == "STUDY";
}

bool QStudyTreeWidget::isItemSeries(QTreeWidgetItem *item)
{
    return item->text(Type) == "SERIES";
}

bool QStudyTreeWidget::isItemImage(QTreeWidgetItem *item)
{
    return item->text(Type) == "IMAGE";
}

QList<QTreeWidgetItem*> QStudyTreeWidget::fillPatient(Patient *patient)
{
    QList<QTreeWidgetItem*> qtreeWidgetItemList;

    foreach (Study *studyToInsert, patient->getStudies())
    {
        
        removeStudy(patient->getStudies().at(0)->getInstanceUID(), patient->getStudies().at(0)->getDICOMSource());

        
        m_addedStudiesByDICOMItemID[m_nextIDICOMItemIDOfStudy] = studyToInsert;

        QTreeWidgetItem *item = new QTreeWidgetItem();

        item->setText(DICOMItemID, QString::number(m_nextIDICOMItemIDOfStudy++));
        item->setIcon(ObjectName, m_iconCloseStudy);
        item->setText(ObjectName, patient->getFullName());
        item->setText(PatientID, patient->getID());
        item->setText(PatientBirth, formatDateTime(patient->getBirthDate(), QTime()));
        item->setText(PatientAge, formatAge(studyToInsert->getPatientAge()));
        item->setText(Modality, studyToInsert->getModalitiesAsSingleString());
        item->setText(Description, studyToInsert->getDescription());
        
        item->setText(Date, formatDateTime(studyToInsert->getDate(), studyToInsert->getTime()));
        item->setText(StudyID, tr("Study %1").arg(studyToInsert->getID()));
        item->setText(Institution, studyToInsert->getInstitutionName());
        item->setText(AccNumber, studyToInsert->getAccessionNumber());
        item->setText(UID, studyToInsert->getInstanceUID());
        
        item->setText(Type, "STUDY");
        item->setText(RefPhysName, studyToInsert->getReferringPhysiciansName());

        
        if (m_maximumExpandTreeItemsLevel > StudyLevel)
        {
            
            
            
            item->addChild(createDummyQTreeWidgetItem());
        }
        qtreeWidgetItemList.append(item);
    }

    return qtreeWidgetItemList;
}

QTreeWidgetItem* QStudyTreeWidget::fillSeries(Series *series)
{
    m_adddSeriesByDICOMItemID[m_nextDICOMItemIDOfSeries]= series;

    QTreeWidgetItem *seriesItem = new QTreeWidgetItem();

    seriesItem->setText(DICOMItemID, QString::number(m_nextDICOMItemIDOfSeries++));
    seriesItem->setIcon(ObjectName, m_iconCloseSeries);
    
    seriesItem->setText(ObjectName, tr("Series %1").arg(series->getSeriesNumber().rightJustified(4, ' ')));
    seriesItem->setText(Modality, series->getModality());

    
    seriesItem->setText(Description, series->getDescription().simplified());

    seriesItem->setText(Date, formatDateTime(series->getDate(), series->getTime()));
    seriesItem->setText(UID, series->getInstanceUID());
    
    seriesItem->setText(Type, "SERIES");

    seriesItem->setText(ProtocolName, series->getProtocolName());
    seriesItem->setText(PPStartDate, series->getPerformedProcedureStepStartDate());
    seriesItem->setText(PPStartTime, series->getPerformedProcedureStepStartTime());
    seriesItem->setText(ReqProcID, series->getRequestedProcedureID());
    seriesItem->setText(SchedProcStep, series->getScheduledProcedureStepID());

    
    if (m_maximumExpandTreeItemsLevel > SeriesLevel)
    {
        
        
        
        seriesItem->addChild(createDummyQTreeWidgetItem());
    }
    return seriesItem;
}

Study* QStudyTreeWidget::getStudyByDICOMItemID(int studyDICOMItemID)
{
    Study *study = NULL;

    if (m_addedStudiesByDICOMItemID.contains(studyDICOMItemID))
    {
        study = m_addedStudiesByDICOMItemID[studyDICOMItemID];
    }

    return study;
}

Series* QStudyTreeWidget::getSeriesByDICOMItemID(int seriesDICOMItemID)
{
    Series *series = NULL;

    if (m_adddSeriesByDICOMItemID.contains(seriesDICOMItemID))
    {
        series = m_adddSeriesByDICOMItemID[seriesDICOMItemID];
    }

    return series;
}

Image* QStudyTreeWidget::getImageByDICOMItemID(int imageDICOMItemID)
{
    Image *image = NULL;

    if (m_addedImagesByDICOMItemID.contains(imageDICOMItemID))
    {
        image = m_addedImagesByDICOMItemID[imageDICOMItemID];
    }

    return image;
}

Study* QStudyTreeWidget::getStudyByQTreeWidgetItem(QTreeWidgetItem *qTreeWidgetItem)
{
    Study *study = NULL;

    if (qTreeWidgetItem)
    {
        if (isItemStudy(qTreeWidgetItem))
        {
            study = getStudyByDICOMItemID(qTreeWidgetItem->text(DICOMItemID).toInt());
        }
        else if (isItemSeries(qTreeWidgetItem))
        {
            study = getStudyByDICOMItemID(qTreeWidgetItem->parent()->text(DICOMItemID).toInt());
        }
        else if (isItemImage(qTreeWidgetItem))
        {
            study = getStudyByDICOMItemID(qTreeWidgetItem->parent()->parent()->text(DICOMItemID).toInt());
        }
    }

    return study;
}

Series* QStudyTreeWidget::getSeriesByQTreeWidgetItem(QTreeWidgetItem *qTreeWidgetItem)
{
    Series *series = NULL;

    if (qTreeWidgetItem)
    {
        if (isItemSeries(qTreeWidgetItem))
        {
            series = getSeriesByDICOMItemID(qTreeWidgetItem->text(DICOMItemID).toInt());
        }
        else if (isItemImage(qTreeWidgetItem))
        {
            series = getSeriesByDICOMItemID(qTreeWidgetItem->parent()->text(DICOMItemID).toInt());
        }
    }

    return series;
}

Image* QStudyTreeWidget::getImageByQTreeWidgetItem(QTreeWidgetItem *qTreeWidgetItem)
{
    Image *image = NULL;

    if (qTreeWidgetItem)
    {
        if (isItemImage(qTreeWidgetItem))
        {
            image = getImageByDICOMItemID(qTreeWidgetItem->text(DICOMItemID).toInt());
        }
    }

    return image;
}

QString QStudyTreeWidget::formatAge(const QString &age) const
{
    QString text(age);

    if (text.length() > 0)
    {
        
        if (text.at(0) == '0')
        {
            text.replace(0, 1, " ");
        }
    }

    return text;
}

QString QStudyTreeWidget::formatDateTime(const QDate &date, const QTime &time) const
{
    QString formatedDateTimeAsQString = "";

    if (!date.isNull() && !time.isNull())
    {
        formatedDateTimeAsQString = date.toString(Qt::ISODate) + "   " + time.toString(Qt::ISODate);
    }
    else if (!date.isNull())
    {
        formatedDateTimeAsQString = date.toString(Qt::ISODate);
    }

    return formatedDateTimeAsQString;
}

void QStudyTreeWidget::currentItemChanged(QTreeWidgetItem *currentItem, QTreeWidgetItem *)
{
    if (currentItem)
    {
        Study *currentStudy = getStudyByQTreeWidgetItem(currentItem);
        Series *currentSeries = getSeriesByQTreeWidgetItem(currentItem);

        if (currentStudy != m_oldCurrentStudy)
        {
            m_oldCurrentStudy = currentStudy;
            emit(currentStudyChanged(currentStudy));
        }

        if (currentSeries != m_oldCurrentSeries)
        {
            m_oldCurrentSeries = currentSeries;
            emit(currentSeriesChanged(currentSeries));
        }
    }
    else
    {
        emit notCurrentItemSelected();
    }
}

QTreeWidgetItem* QStudyTreeWidget::createDummyQTreeWidgetItem()
{
    QTreeWidgetItem *dummyItem = new QTreeWidgetItem();
    dummyItem->setText(Type, TypeTextForDummyExpandableItems);

    return dummyItem;
}

bool QStudyTreeWidget::isDummyQTreeWidgetItem(QTreeWidgetItem *dummyQTreeWidgetItem)
{
    return dummyQTreeWidgetItem->text(Type) == TypeTextForDummyExpandableItems;
}

void QStudyTreeWidget::itemExpanded(QTreeWidgetItem *itemExpanded)
{
    
    
    if (isDummyQTreeWidgetItem(itemExpanded))
    {
        return;
    }

    
    
    
    if (!m_qTreeWidgetItemHasBeenDoubleClicked)
    {
        
        
        qDeleteAll(itemExpanded->takeChildren());

        if (isItemStudy(itemExpanded))
        {
            itemExpanded->setIcon(ObjectName, m_iconOpenStudy);
            emit (requestedSeriesOfStudy(getStudyByDICOMItemID(itemExpanded->text(DICOMItemID).toInt())));
        }
        else if (isItemSeries(itemExpanded))
        {
            itemExpanded->setIcon(ObjectName, m_iconOpenSeries);
            emit (requestedImagesOfSeries(getSeriesByDICOMItemID(itemExpanded->text(DICOMItemID).toInt())));
        }
    }
    else
    {
        m_qTreeWidgetItemHasBeenDoubleClicked = false;
        m_studyTreeView->collapseItem(itemExpanded);
    }
}

void QStudyTreeWidget::itemCollapsed(QTreeWidgetItem *itemCollapsed)
{
    
    
    

    if (!m_qTreeWidgetItemHasBeenDoubleClicked)
    {
        if (isItemStudy(itemCollapsed))
        {
            itemCollapsed->setIcon(ObjectName, m_iconCloseStudy);
        }
        else if (isItemSeries(itemCollapsed))
        {
            itemCollapsed->setIcon(ObjectName, m_iconCloseSeries);
        }
    }
    else
    {
        m_qTreeWidgetItemHasBeenDoubleClicked = false;
        m_studyTreeView->expandItem (itemCollapsed);
    }

}

void QStudyTreeWidget::doubleClicked(QTreeWidgetItem *item, int)
{
    
    if (item == NULL)
    {
        return;
    }

    if (isItemStudy(item))
    {
        emit(studyDoubleClicked());
    }
    else if (isItemSeries(item))
    {
        emit(seriesDoubleClicked());
    }
    else if (isItemImage(item))
    {
        emit(imageDoubleClicked());
    }

    
    
    
    m_qTreeWidgetItemHasBeenDoubleClicked = true;
}

void QStudyTreeWidget::keyPressEvent(QKeyEvent*)
{
    
    
    
}

}
