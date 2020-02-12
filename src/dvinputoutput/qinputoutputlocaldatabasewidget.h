
#ifndef DVIEWQINPUTOUTPUTLOCALDATABASEWIDGET_H
#define DVIEWQINPUTOUTPUTLOCALDATABASEWIDGET_H

#include "ui_qinputoutputlocaldatabasewidgetbase.h"

#include "localdatabasemanager.h"
#include "qdeleteoldstudiesthread.h"
#include "dicommask.h"
#include "pacsdevice.h"
#include "pacsjob.h"

#include <QMenu>


class QString;

namespace dview {


class Patient;
class StatsWatcher;
class QCreateDicomdir;
class Study;
class QWidgetSelectPacsToStoreDicomImage;
class SendDICOMFilesToPACSJob;

 
                                                                                        
   
class QInputOutputLocalDatabaseWidget : public QWidget, private Ui::QInputOutputLocalDatabaseWidgetBase {
Q_OBJECT

public:
    QInputOutputLocalDatabaseWidget(QWidget *parent = 0);
    ~QInputOutputLocalDatabaseWidget();

    
    void queryStudy(DicomMask queryMask);

    
    
    
    
    void setQCreateDicomdir(QCreateDicomdir *qcreateDicomdir);

    
    void clear();

    
    void sendDICOMFilesToPACS(PacsDevice pacsDevice, QList<Image*> images);

public slots:

    
    
    
    
    void view(QList<DicomMask> dicomMaskStudiesToView, bool loadOnly = false);
    void view(QString studyInstanceUID, bool loadOnly = false);

    
    void addStudyToQStudyTreeWidget(QString studyInstanceUID);

    
    void removeStudyFromQStudyTreeWidget(QString studyInstanceUID);

signals:
    
    void clearSearchTexts();

    
    
    void viewPatients(QList<Patient*> patientsToView, bool onlyLoad);

private:
    
    void createConnections();

    
    void createContextMenuQStudyTreeWidget();

    
    bool showDatabaseManagerError(LocalDatabaseManager::LastError error, const QString &doingWhat = "");

    
    
    
    void deleteOldStudies();

    
    QList<Image*> getAllImagesFromPatient(Patient *patient);

private slots:
    
    void requestedSeriesOfStudy(Study *studyRequestedSeries);

    
    void setSeriesToSeriesListWidget(Study *study);

    void currentSeriesOfQStudyTreeWidgetChanged(Series *series);

    void currentSeriesChangedOfQSeriesListWidget(const QString &studyInstanceUID, const QString &seriesInstanceUID);

    
    void deleteSelectedItemsFromLocalDatabase();

    
    
    void deleteOldStudiesThreadFinished();

    
    void addSelectedStudiesToCreateDicomdirList();

    
    void viewFromQSeriesListWidget(QString studyInstanceUID, QString seriesInstanceUID);

    
    void viewFromQStudyTreeWidget();

    
    void selectedStudiesStoreToPacs();

    
    void qSplitterPositionChanged();

    
    void sendSelectedStudiesToSelectedPacs();

    
    void sendDICOMFilesToPACSJobFinished(PACSJobPointer);

    
    
    void newPACSJobEnqueued(PACSJobPointer);

private:
    QMenu m_contextMenuQStudyTreeWidget;
    QDeleteOldStudiesThread m_qdeleteOldStudiesThread;
    QCreateDicomdir *m_qcreateDicomdir;
    StatsWatcher *m_statsWatcher;
    QWidgetSelectPacsToStoreDicomImage *m_qwidgetSelectPacsToStoreDicomImage;

};

};

#endif
