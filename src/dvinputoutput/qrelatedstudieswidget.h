#ifndef DVIEWQRELATEDSTUDIESWIDGET_H
#define DVIEWQRELATEDSTUDIESWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>
#include <QHash>
#include <QButtonGroup>
#include <QRadioButton>

class QTreeWidgetItem;

namespace dview {

class Study;
class RelatedStudiesManager;
class Patient;
class QTreeWidgetWithSeparatorLine;

class QRelatedStudiesWidget : public QFrame {
Q_OBJECT
public:
    QRelatedStudiesWidget(RelatedStudiesManager *relatedStudiesManager, QWidget *parent = 0);
    ~QRelatedStudiesWidget();

    
    void searchStudiesOf(Patient *patient);

    
    void setCurrentStudy(const QString &studyUID);

public slots:
    virtual void setVisible(bool visible);

    
    void updateList();

    
    
    void toggleComparativeMode();

signals:
    
    void downloadingStudies();

    
    void studiesDownloaded();

    
    void workingStudiesChanged(const QString&, const QString&);

private:
    
    void createConnections();
    
    void initializeTree();
    
    void initializeLookingForStudiesWidget();
    
    void insertStudyToTree(Study *study);
    
    void updateWidgetWidth();
    
    
    void updateWidgetHeight();

    
    void increaseNumberOfDownladingStudies();
    void decreaseNumberOfDownladingStudies();

    void initializeSearch();

    
    void highlightQTreeWidgetItem(QTreeWidgetItem *item);

    
    QStringList removeNonImageModalities(const QStringList &studiesModalities);
    
    
    bool hasToHighlightStudy(Study *study);

    
    
    void updateVisibleCurrentRadioButtons();
    void updateVisiblePriorRadioButtons();

    
    void notifyWorkingStudiesChangedIfReady();

    
    void insertStudiesToTree(const QList<Study*> &studiesList);

private slots:
    
    void queryStudiesFinished(const QList<Study*> &studiesList);

    
    void retrieveAndLoadStudy(const QString &studyInstanceUID);

    
    void studyRetrieveStarted(QString studyInstanceUID);
    void studyRetrieveFinished(QString studyInstanceUID);
    void studyRetrieveFailed(QString studyInstanceUID);
    void studyRetrieveCancelled(QString studyInstanceUID);

    
    void addLoadedStudy(Study *study);

    
    
    void currentStudyRadioButtonClicked(const QString &studyInstanceUID);
    void priorStudyRadioButtonClicked(const QString &studyInstanceUID);

    
    void onStudyAdded(Study *study);

private:
    
    enum Status { Initialized = 0, Pending = 1, Downloading = 2, Finished = 3, Failed = 4, Cancelled = 5 };
    enum Columns { CurrentStudy = 0, PriorStudy = 1, DownloadingStatus = 2, DownloadButton = 3, Modality = 4, Description = 5, Date = 6, Name = 7 };

    
    struct StudyInfo
    {
        Study *study;
        QTreeWidgetItem *item;
        Status status;
        QLabel *statusIcon;
        QPushButton *downloadButton;
        QRadioButton *currentRadioButton;
        QRadioButton *priorRadioButton;
    };

    
    QHash<QString, StudyInfo*> m_infomationPerStudy;
    
    QTreeWidgetWithSeparatorLine *m_relatedStudiesTree;
    
    QWidget *m_lookingForStudiesWidget;
    
    RelatedStudiesManager *m_relatedStudiesManager;
    
    int m_numberOfDownloadingStudies;
    
    Patient *m_patient;

    
    QButtonGroup m_currentStudyRadioGroup;
    QButtonGroup m_priorStudyRadioGroup;

    
    QString m_studyInstanceUIDOfCurrentStudy;
    QString m_studyInstanceUIDOfPriorStudy;

    
    QStringList m_modalitiesOfStudiesToHighlight;
};

}
#endif 
