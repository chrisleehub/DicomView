#ifndef DVIEWQ2DVIEWERWIDGET_H
#define DVIEWQ2DVIEWERWIDGET_H

#include "ui_q2dviewerwidgetbase.h"


class QAction;

namespace dview {

class StatsWatcher;
class QFusionBalanceWidget;
class QFusionLayoutWidget;
class QViewerCommand;

 
                                                                                                                                                       
                                                                   
  
class Q2DViewerWidget : public QStackedWidget, private ::Ui::Q2DViewerWidgetBase {
Q_OBJECT
public:
    Q2DViewerWidget(QWidget *parent = 0);
    ~Q2DViewerWidget();

    
    void setSelected(bool option);

    
    Q2DViewer* getViewer();

    
    bool hasPhases();

    
    void setDefaultAction(QAction *synchronizeAction);

    void setInput(Volume *input);
    void setInputAsynchronously(Volume *input, QViewerCommand *command = 0);
    void setInputAsynchronously(const QList<Volume*> &inputList, QViewerCommand *command = nullptr);

    
    void enableSynchronizationButton(bool enable);

public slots:
    
    
    void enableSynchronization(bool enable);

signals:
    
    void selected(Q2DViewerWidget *viewer);

    void manualSynchronizationStateChanged(bool enable);

    
    void doubleClicked(Q2DViewerWidget *viewer);

    
    
    void fusionLayout2x1FirstRequested(const QList<Volume*> &volumes, const AnatomicalPlane &anatomicalPlane);
    
    
    void fusionLayout2x1SecondRequested(const QList<Volume*> &volumes, const AnatomicalPlane &anatomicalPlane);
    
    
    void fusionLayout3x1Requested(const QList<Volume*> &volumes, const AnatomicalPlane &anatomicalPlane);
    
    void fusionLayout2x3FirstRequested(const QList<Volume*> &volumes);
    
    void fusionLayout2x3SecondRequested(const QList<Volume*> &volumes);
    
    void fusionLayout3x3Requested(const QList<Volume*> &volumes);
    
    void fusionLayoutMprRightRequested(const QList<Volume*> &volumes);

protected:
    
    void mousePressEvent(QMouseEvent *mouseEvent);

private:
    
    void createConnections();

    
    void setSliderBarWidgetsEnabled(bool enabled);

private slots:
    
    
    
    
    void updateViewerSliceAccordingToSliderAction(int action);

    void updateInput(Volume *input);

    
    void setAsActiveViewer();
    
    
    void emitSelectedViewer();

    
    void resetSliderRangeAndValue();

    
    
    void updateProjectionLabel();

    
    void setSliderBarWidgetsEnabledFromViewerStatus();

    
    
    void resetFusionOptions();

    
    void emitDoubleClicked();

    
    void requestFusionLayout2x1First();
    
    void requestFusionLayout2x1Second();
    
    void requestFusionLayout3x1();
    
    void requestFusionLayout2x3First();
    
    void requestFusionLayout2x3Second();
    
    void requestFusionLayout3x3();
    
    void requestFusionLayoutMprRight();

private:
    
    QAction *m_synchronizeButtonAction;

    
    StatsWatcher *m_statsWatcher;

    
    QFusionBalanceWidget *m_fusionBalanceWidget;

    
    QFusionLayoutWidget *m_fusionLayoutWidget;

};

};

#endif
