#ifndef DVIEWQ3DVIEWEREXTENSION_H
#define DVIEWQ3DVIEWEREXTENSION_H

#include "ui_q3dviewerextensionbase.h"

#include <QDir>
#include <QMap>

#include "transferfunction.h"

class QAction;
class QModelIndex;
class QStandardItemModel;

namespace dview {

class Q3DViewer;
class Volume;
class ToolManager;

 
      
 
class Q3DViewerExtension : public QWidget, private ::Ui::Q3DViewerExtensionBase {
Q_OBJECT
public:
    Q3DViewerExtension(QWidget *parent = 0);
    virtual ~Q3DViewerExtension();

    
    void setInput(Volume *input);

public slots:
    
    void applyPresetClut(const QString &clutName);

    
    void applyClut(const TransferFunction &clut, bool preset = false);

    void setScalarRange(double min, double max);

    void updateUiForBlendMode(int blendModeIndex);

    
    void updateView(bool fast = true);

private:
    
    void initializeTools();

    
    void loadClutPresets();

    
    void loadRenderingStyles();

    
    void createConnections();

    
    void enableAutoUpdate();
    
    void disableAutoUpdate();

private slots:
    void render();
    void loadClut();
    void saveClut();
    void switchEditor();
    void applyEditorClut();
    void toggleClutEditor();
    void hideClutEditor();
    
    void setCustomStyleButtonStateBySplitter();
    void changeViewerTransferFunction();
    void applyRenderingStyle(const QModelIndex &index);
    void showScreenshotsExporterDialog();

private:
    
    Volume *m_input;

    
    ToolManager *m_toolManager;

    
    QDir m_clutsDir;
    
    QMap<QString, QString> m_clutNameToFileName;

    
    TransferFunction m_currentClut;

    
    bool m_firstInput;

    
    QStandardItemModel *m_renderingStyleModel;

    
    QTimer *m_timer;
};

} 

#endif
