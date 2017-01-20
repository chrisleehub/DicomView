
#ifndef DVIEWQINPUTOUTPUTDICOMDIRWIDGET_H
#define DVIEWQINPUTOUTPUTDICOMDIRWIDGET_H

#include "ui_qinputoutputdicomdirwidgetbase.h"

#include "dicomdirimporter.h"
#include "dicomdirreader.h"

#include <QMenu>


class QString;

namespace dview {


class DicomMask;
class Patient;
class StatsWatcher;

 
                                                                            
   
class QInputOutputDicomdirWidget : public QWidget, private Ui::QInputOutputDicomdirWidgetBase {
Q_OBJECT

public:
    
    QInputOutputDicomdirWidget(QWidget *parent = 0);
    ~QInputOutputDicomdirWidget();

    
    void queryStudy(DicomMask queryMask);

    
    void clear();

public slots:
    
    
    bool openDicomdir();

signals:
    
    void clearSearchTexts();

    
    void viewPatients(QList<Patient*>);

    
    void studyRetrieved(QString studyInstanceUID);

private:
    
    void createConnections();

    
    void createContextMenuQStudyTreeWidget();

    
    void showDICOMDIRImporterError(QString studyInstanceUID, DICOMDIRImporter::DICOMDIRImporterError error);

private slots:
    
    void requestedSeriesOfStudy(Study *studyRequestedSeries);

    
    void requestedImagesOfSeries(Series *seriesRequestedImages);

    
    void retrieveSelectedStudies();

    
    void view();

private:
    QMenu m_contextMenuQStudyTreeWidget;

    
    DICOMDIRReader m_readDicomdir;
    StatsWatcher *m_statsWatcher;
};

};

#endif
