#ifndef DVIEWQSERIESTHUMBNAILPREVIEWTWIDGET_H
#define DVIEWQSERIESTHUMBNAILPREVIEWTWIDGET_H

#include "ui_qseriesthumbnailpreviewwidgetbase.h"

namespace dview {

class Series;

 
                                                                                            
   
class QSeriesThumbnailPreviewWidget : public QWidget, private Ui::QSeriesThumbnailPreviewWidgetBase {
Q_OBJECT
public:
    
    QSeriesThumbnailPreviewWidget(QWidget *parent = 0);

    
    void insertSeries(QString studyInstanceUID, Series *series);

    
    void removeSeries(const QString &seriesInstanceUID);

public slots:
    
    void setCurrentSeries(const QString &seriesUID);

    
    void clear();

signals:
    
    void seriesThumbnailClicked(const QString &studyInstanceUID, const QString &seriesInstanceUID);

    
    void seriesThumbnailDoubleClicked(QString studyInstanceUID, QString seriesInstanceUID);

private:
    
    void createConnections();

    
    QString getSeriesThumbnailDescription(Series *series);

private slots:
    
    void seriesClicked(QString IDThumbnail);

    
    void seriesDoubleClicked(QString IDThumbnail);

private:
    
    QHash<QString, QString> m_studyInstanceUIDBySeriesInstanceUID;

    
    QStringList m_DICOMModalitiesNonImage;
    
    int m_positionOfLastInsertedThumbnail;
};

}

#endif
