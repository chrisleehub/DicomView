// note: reviewed
﻿#ifndef DVIEWVIEWERSLAYOUT_H
#define DVIEWVIEWERSLAYOUT_H

#include <QWidget>

#include <QMap>
#include <QSet>

namespace dview {

class AnatomicalPlane;
class Q2DViewerWidget;
class RelativeGeometryLayout;
class Volume;

 
                                                                           
                                                         
   
class ViewersLayout : public QWidget {
Q_OBJECT
public:
    ViewersLayout(QWidget *parent = 0);
    ~ViewersLayout();

    
    Q2DViewerWidget* getSelectedViewer() const;

    
    
    int getNumberOfViewers() const;

    
    
    Q2DViewerWidget* getViewerWidget(int number) const;

    
    void setGrid(int rows, int columns);
    void setGridInArea(int rows, int columns, const QRectF &geometry);

    
    Q2DViewerWidget* addViewer(const QRectF &geometry);

    
    
    void cleanUp();
    void cleanUp(const QRectF &geometry);

    QRectF convertGeometry(const QRectF &viewerGeometry, const QRectF &newGeometry);

    
    void mapViewersToNewGeometry(const QRectF &oldGeometry, const QRectF &newGeometry);

    
    
    QRectF getGeometryOfViewer(Q2DViewerWidget *viewer) const;

    
    QList<Q2DViewerWidget *> getViewersInsideGeometry(const QRectF &geometry);

public slots:
    
    void setSelectedViewer(Q2DViewerWidget *viewer);

    
    void toggleMaximization(Q2DViewerWidget *viewer);

signals:
    
    void viewerAdded(Q2DViewerWidget *viewer);

    
    void viewerRemoved(Q2DViewerWidget *viewer);

    
    
    void viewerHidden(Q2DViewerWidget *viewer);

    
    void viewerShown(Q2DViewerWidget *viewer);

    
    void selectedViewerChanged(Q2DViewerWidget *viewer);

    void manualSynchronizationStateChanged(bool enable);

    
    void fusionLayout2x1FirstRequested(const QList<Volume*> &volumes, const AnatomicalPlane &anatomicalPlane);
    
    void fusionLayout2x1SecondRequested(const QList<Volume*> &volumes, const AnatomicalPlane &anatomicalPlane);
    
    void fusionLayout3x1Requested(const QList<Volume*> &volumes, const AnatomicalPlane &anatomicalPlane);
    
    void fusionLayout2x3FirstRequested(const QList<Volume*> &volumes);
    
    void fusionLayout2x3SecondRequested(const QList<Volume*> &volumes);
    
    void fusionLayout3x3Requested(const QList<Volume*> &volumes);
    
    void fusionLayoutMprRightRequested(const QList<Volume*> &volumes);

private:
    
    Q2DViewerWidget* getNewQ2DViewerWidget();

    
    void deleteQ2DViewerWidget(Q2DViewerWidget *viewer);

    
    
    
    void setViewerGeometry(Q2DViewerWidget *viewer, const QRectF &geometry);

    
    void hideViewer(Q2DViewerWidget *viewer);

    
    void showViewer(Q2DViewerWidget *viewer);

    
    void demaximizeViewersIntersectingGeometry(const QRectF &geometry);

private:
    RelativeGeometryLayout *m_layout;

    
    Q2DViewerWidget *m_selectedViewer;

    
    struct MaximizationData
    {
        QRectF normalGeometry;
        QSet<Q2DViewerWidget*> occludedViewers;
    };

    
    QMap<Q2DViewerWidget*, MaximizationData> m_maximizedViewers;

};

}

#endif
