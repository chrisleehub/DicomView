#ifndef DVIEWQTHUMBNAILSPREVIEWWIDGET
#define DVIEWQTHUMBNAILSPREVIEWWIDGET

#include "ui_qthumbnailsspreviewwidgetbase.h"
#include <QWidget>
#include <QHash>
#include <QStringList>
#include <QAbstractItemView>

class QPixmap;
class QListWidgetItem;

namespace dview {


 
                                                                                                                                                       
   
class QThumbnailsPreviewWidget : public QWidget, private Ui::QThumbnailsPreviewWidgetBase {
Q_OBJECT
public:
    
    QThumbnailsPreviewWidget(QWidget *parent = 0);

    
    void append(QString IDThumbnail, const QPixmap &thumbnail, QString thumbnailDescription);

    
    void insert(int position, QString IDThumbnail, const QPixmap &thumbnail, QString thumbnailDescription);

    
    void remove(QString IDThumbnail);

    
    void setCurrentThumbnail(QString IDThumbnail);

    
    QStringList getSelectedThumbnailsID();

    
    void setSelectionMode(QAbstractItemView::SelectionMode selectionMode);
    QAbstractItemView::SelectionMode getSelectionMode();

public slots:
    
    void clear();

signals:
    
    void thumbnailClicked(const QString &IDThumbnail);
    
    void thumbnailDoubleClicked(const QString &IDThumbnail);

private:
    
    QListWidgetItem* createQListWidgetItem(QString IDThumbnail, const QPixmap &thumbnail, QString thumbnailDescription);

    
    QListWidgetItem *getQListWidgetItem(QString IDThumbnail);

    
    void createConnections();

private slots:
    
    
    void itemClicked(QListWidgetItem *item);

    
    
    void itemDoubleClicked(QListWidgetItem *item);

private:
    
    static const int scaledSeriesSizeX;
    
    static const int scaledSeriesSizeY;

    
    QHash<QString, QString> m_HashSeriesStudy;
    
    QStringList m_nonDicomImageSeriesList;

    
    int m_lastInsertedImageRow;
};

}

#endif
