#ifndef DVIEWQSTUDYTREEWIDGET_H
#define DVIEWQSTUDYTREEWIDGET_H

#include "ui_qstudytreewidgetbase.h"

#include <QMenu>
#include <QList>

#include "dicomsource.h"


class QString;

namespace dview {


class Study;
class Patient;
class Series;
class Image;
class DicomMask;

 
                                                                                 
                                                                                                                                                  
                                                                                                                                                   
                                                                                                                                        
                                                   

                                                                                                                                                                             
                                                                                                                                                                                   
                          
 
class QStudyTreeWidget : public QWidget, private Ui::QStudyTreeWidgetBase {
Q_OBJECT
public:
    enum ItemTreeLevels { StudyLevel = 0, SeriesLevel = 1, ImageLevel = 2 };

    
    enum ColumnIndex { ObjectName = 0, PatientID = 1, PatientAge = 2, Description = 3, Modality = 4, Date = 5, Time = 6,
    DICOMItemID = 7, Institution = 8, UID = 9, StudyID = 10, ProtocolName = 11, AccNumber = 12, Type = 13,
    RefPhysName = 14, PPStartDate = 15, PPStartTime = 16, ReqProcID = 17, SchedProcStep = 18, PatientBirth = 19 };

    QStudyTreeWidget(QWidget *parent = 0);

    
    
    void setUseDICOMSourceToDiscriminateStudies(bool discrimateStudiesByDicomSource);
    bool getUseDICOMSourceToDiscriminateStudies();

    
    
    void insertPatientList(QList<Patient*> patientList);

    
    void insertPatient(Patient *patient);

    
    void insertSeriesList(const QString &studyIstanceUID, QList<Series*> seriesList);

    
    void insertImageList(const QString &studyInstanceUID, const QString &seriesInstanceUID, QList<Image*> imageList);

    
    void removeStudy(const QString &studyInstanceUIDToRemove, const DICOMSource &dicomSourceStudyToRemove = DICOMSource());

    
    
    void removeSeries(const QString &studyInstanceUIDToRemove, const QString &seriesInstanceUIDToRemove, const DICOMSource &dicomSourceSeriesToRemove = DICOMSource());

    
    
    
    
    
    
    
    
    QList<QPair<DicomMask, DICOMSource> > getDicomMaskOfSelectedItems();

    
    void setSortByColumn(QStudyTreeWidget::ColumnIndex sortColumn, Qt::SortOrder sortOrder);
    QStudyTreeWidget::ColumnIndex getSortColumn();
    Qt::SortOrder getSortOrderColumn();

    
    void sort();

    
    
    
    Study* getStudy(const QString &studyInstanceUID, const DICOMSource &dicomSourceOfStudy = DICOMSource());
    Series* getSeries(const QString &studyInstanceUID, const QString &seriesInstanceUID, const DICOMSource &dicomSourceOfSeries = DICOMSource());

    
    void setContextMenu(QMenu *contextMenu);

    
    QTreeWidget* getQTreeWidget() const;

    
    void setMaximumExpandTreeItemsLevel(QStudyTreeWidget::ItemTreeLevels maximumExpandTreeItemsLevel);
    QStudyTreeWidget::ItemTreeLevels getMaximumExpandTreeItemsLevel();

public slots:
    
    void setCurrentSeries(const QString &studyInstanceUID, const QString &seriesInstanceUID, const DICOMSource &dicomSource = DICOMSource());

    
    void clear();

signals:
    
    
    void currentStudyChanged(Study *currentStudy);

    
    
    void currentSeriesChanged(Series *currentSeries);

    
    
    void studyDoubleClicked();

    
    void seriesDoubleClicked();

    
    void imageDoubleClicked();

    
    void notCurrentItemSelected();

    
    void requestedSeriesOfStudy(Study *studyRequestedSeries);
    void requestedImagesOfSeries(Series *seriesRequestedImage);

protected:
    
    void contextMenuEvent(QContextMenuEvent *event);

    void keyPressEvent(QKeyEvent*) override;

private:
    
    void createConnections();

    
    void initialize();

    
    QTreeWidgetItem* getStudyQTreeWidgetItem(const QString &studyUID, const DICOMSource &studyDICOMSource);

    
    QTreeWidgetItem* getSeriesQTreeWidgetItem(const QString &studyUID, const QString &seriesUID, const DICOMSource &seriesDICOMSource);

    
    bool isItemStudy(QTreeWidgetItem *);
    bool isItemSeries(QTreeWidgetItem *);
    bool isItemImage(QTreeWidgetItem *);

    
    QList<QTreeWidgetItem*> fillPatient(Patient *);

    
    QTreeWidgetItem* fillSeries(Series *serie);

    
    Study* getStudyByDICOMItemID(int studyDICOMItemID);
    Series* getSeriesByDICOMItemID(int seriesDICOMItemID);
    Image* getImageByDICOMItemID(int imageDICOMItemID);

    
    
    Study* getStudyByQTreeWidgetItem(QTreeWidgetItem *qTreeWidgetItem);
    Series* getSeriesByQTreeWidgetItem(QTreeWidgetItem *qTreeWidgetItem);
    Image* getImageByQTreeWidgetItem(QTreeWidgetItem *qTreeWidgetItem);

    
    QString formatAge(const QString &age) const;

    
    
    QString formatDateTime(const QDate &date, const QTime &time) const;

    
    QTreeWidgetItem* createDummyQTreeWidgetItem();

    
    bool isDummyQTreeWidgetItem(QTreeWidgetItem *);

private slots:
    
    void currentItemChanged(QTreeWidgetItem *current, QTreeWidgetItem *previous);

    
    void itemExpanded(QTreeWidgetItem *itemExpanded);

    
    void itemCollapsed(QTreeWidgetItem *itemCollapsed);

    
    void doubleClicked(QTreeWidgetItem *, int);

private:
    static const QString TypeTextForDummyExpandableItems;

    int m_nextIDICOMItemIDOfStudy;
    int m_nextDICOMItemIDOfSeries;
    int m_nextDICOMItemIDOfImage;

    QList<Patient*> m_addedPatients;
    QHash<int, Study*> m_addedStudiesByDICOMItemID;
    QHash<int, Series*> m_adddSeriesByDICOMItemID;
    QHash<int, Image*> m_addedImagesByDICOMItemID;

    
    QMenu *m_contextMenu;

    
    Study *m_oldCurrentStudy;
    Series *m_oldCurrentSeries;

    bool m_qTreeWidgetItemHasBeenDoubleClicked;
    bool m_useDICOMSourceToDiscriminateStudies;

    
    QIcon m_iconOpenStudy, m_iconCloseStudy, m_iconOpenSeries, m_iconCloseSeries, m_iconDicomFile;

    QStudyTreeWidget::ItemTreeLevels m_maximumExpandTreeItemsLevel;
};

} 

#endif
