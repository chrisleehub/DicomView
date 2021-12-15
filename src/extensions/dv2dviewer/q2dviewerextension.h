#ifndef DVIEWQ2DVIEWEREXTENSION_H
#define DVIEWQ2DVIEWEREXTENSION_H

#include "ui_q2dviewerextensionbase.h"
#include <QWidget>


class QAction;

namespace dview {


class Volume;
class ToolManager;
class ToolConfiguration;
class HangingProtocol;
class TransferFunctionModel;

class Patient;
class Study;

class Q2DViewerWidget;
class Q2DViewer;

class QHangingProtocolsWidget;
class TableMenu;
class QDICOMDumpBrowser;
class StatsWatcher;
class LayoutManager;

#ifndef DICOMVIEWER_LITE
class QRelatedStudiesWidget;
class RelatedStudiesManager;
class AutomaticSynchronizationManager;
class SyncActionManager;
class ViewersLayoutToSyncActionManagerAdapter;
class SyncActionsConfigurationHandler;
#endif

 
                                                           
   
class Q2DViewerExtension : public QWidget, private Ui::Q2DViewerExtensionBase {
Q_OBJECT
public:
    Q2DViewerExtension(QWidget *parent = 0);
    ~Q2DViewerExtension();

#ifdef DICOMVIEWER_LITE
    
    void setInput(Volume *input);
#endif

    
    void setPatient(Patient *patient);

    
    Patient* getPatient() const;

    
    void setCurrentStudy(const QString &studyUID);

protected:
    
    bool eventFilter(QObject *watched, QEvent *event) override;
    
    void resizeEvent(QResizeEvent *event) override;
    
    void showEvent(QShowEvent *event) override;

private:
    
    void createConnections();

    
    void readSettings();
    void writeSettings();

    
    void initializeTools();

    
    void setupDefaultToolsForModalities(const QStringList &modalities);
    
    
    void setupDefaultLeftButtonTool();

    
    void setupLayoutManager();

    
    void showWidgetBelowButton(QWidget *widget, QAbstractButton *button);

    
    void updateTransferFunctionComboBox(TransferFunctionModel *transferFunctionModel);

private slots:
    
    
    void updateDICOMInformationButton();

    
    void updateExporterToolButton();

    
    void activateNewViewer(Q2DViewerWidget *newViewerWidget);

    
    void changeSelectedViewer(Q2DViewerWidget *viewerWidget);

    
    void enableMaximumThicknessMode(bool enable);

    
    void showAvailableHangingProtocolsMenu();

    
    void showViewersLayoutGridTable();

    
    void showImageOverlays(bool show);

    
    void showDisplayShutters(bool show);

    
    void showViewersTextualInformation(bool show);
    
    
    void showDicomDumpCurrentDisplayedImage();

#ifndef DICOMVIEWER_LITE
    
    void showScreenshotsExporterDialog();

    
    void resetAllViewersToAxial();
    
    void resetAllViewersToSagittal();
    
    void resetAllViewersToCoronal();
#endif

    
    
    
    void disableSynchronization();

#ifndef DICOMVIEWER_LITE
    
    void enableAutomaticSynchronizationToViewer(bool enable);

    
    void changeToRelatedStudiesDownloadingIcon();
    void changeToRelatedStudiesDefaultIcon();

    
    void showRelatedStudiesWidget();
    
    
    void activateManualSynchronizationInAllViewers();

    
    void deactivateManualSynchronizationInAllViewers();

    
    void manualSynchronizationActivated(bool enable);

    
    void setupPropagation();
#endif

    
    void setGrid(int rows, int columns);

    
    
    void updateTransferFunctionComboBoxWithCurrentViewerModel();

    
    void updateExternalApplicationsWithCurrentView(Volume* volume);

    
    void setTransferFunctionToCurrentViewer(int transferFunctionIndex);

    
    
    void handleViewerDoubleClick(Q2DViewerWidget *viewerWidget);

    
    void setWorkingStudies(const QString &currentStudyUID, const QString &priorStudyUID);

    
    void setFusionLayout2x1First(const QList<Volume*> &volumes, const AnatomicalPlane &anatomicalPlane);
    
    void setFusionLayout2x1Second(const QList<Volume*> &volumes, const AnatomicalPlane &anatomicalPlane);
    
    void setFusionLayout3x1(const QList<Volume*> &volumes, const AnatomicalPlane &anatomicalPlane);
    
    void setFusionLayout2x3First(const QList<Volume*> &volumes);
    
    void setFusionLayout2x3Second(const QList<Volume*> &volumes);
    
    void setFusionLayout3x3(const QList<Volume*> &volumes);
    
    void setFusionLayoutMprRight(const QList<Volume*> &volumes);

private:
    
    QAction *m_singleShotAction;
    QAction *m_multipleShotAction;
    QAction *m_screenShotTriggerAction;
    QAction *m_showOverlaysAction;
    QAction *m_showViewersTextualInformationAction;
    QAction *m_showDisplayShuttersAction;
    QAction *m_synchronizeAllAction;
    QAction *m_desynchronizeAllAction;
    QAction *m_propagationAction;

#ifndef DICOMVIEWER_LITE
    QAction *m_allViewersAxialAction;
    QAction *m_allViewersSagittalAction;
    QAction *m_allViewersCoronalAction;
#endif

    
    QCustomWindowLevelDialog *m_customWindowLevelDialog;

    
    QDICOMDumpBrowser *m_dicomDumpCurrentDisplayedImage;

    
    Patient *m_patient;

    
    QHangingProtocolsWidget *m_hangingProtocolsMenu;

    
    TableMenu *m_viewersLayoutGrid;

    
    ToolManager *m_toolManager;

    
    QString m_profile;

    
    Q2DViewerWidget *m_lastSelectedViewer;

    
    StatsWatcher *m_statsWatcher;
    
    
    LayoutManager *m_layoutManager;

#ifndef DICOMVIEWER_LITE
    
    QRelatedStudiesWidget *m_relatedStudiesWidget;

    
    RelatedStudiesManager *m_relatedStudiesManager;

    SyncActionsConfigurationHandler *m_syncActionsConfigurationHandler;
    SyncActionManager *m_syncActionManager;
    ViewersLayoutToSyncActionManagerAdapter *m_layoutToSyncActionManagerAdapter;
#endif

    
    TransferFunctionModel *m_emptyTransferFunctionModel;

    
    QString m_currentStudyUID;

};

} 

#endif
