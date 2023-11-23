#ifndef DVIEWQ2DVIEWERCONFIGURATIONSCREEN_H
#define DVIEWQ2DVIEWERCONFIGURATIONSCREEN_H

#include "ui_q2dviewerconfigurationscreenbase.h"

namespace dview {

 
                                         
  
class Q2DViewerConfigurationScreen : public QWidget, private Ui::Q2DViewerConfigurationScreenBase {
Q_OBJECT
public:
    Q2DViewerConfigurationScreen(QWidget *parent = 0);
    ~Q2DViewerConfigurationScreen();

private:
    
    void initialize();
    
    
    void createConnections();

    
    void initializeModalitiesGroupBox(const QString &settingName, QModalitiesSelectorGroupBox *groupBox);
    
    
    void initializeMagnifyingGlassToolZoomFactor();

    
    void initializeMeasurementsVerbosity();
    
    
    void initializeSUVMeasurementType();

    
    void initializeCrosshairSize();

private slots:
    
    void updateSliceScrollLoopSetting(bool enable);
    void updatePhaseScrollLoopSetting(bool enable);
    void updateWheelVolumeScrollSetting(bool enable);
    void updateMouseWraparoundSetting(bool enable);
    void updateReferenceLinesForMRSetting(bool enable);
    void updateReferenceLinesForCTSetting(bool enable);
    void updateModalitiesWithZoomByDefaultSetting(const QStringList &modalities);
    void updateModalitiesWithPropagationByDefaultSetting(const QStringList &modalities);
    void updateMagnifyingGlassZoomFactorSetting();
    void updateMeasurementVerbositySetting();
    void updateSUVMeasurementTypeSetting();
    void updateAutomaticSynchronizationForMRSetting(bool enable);
    void updateAutomaticSynchronizationForCTSetting(bool enable);
    
    void updateCrosshairInnerDiameter(int value);
    
    void updateCrosshairOuterDiameter(int value);

private:
    
    void updateCrosshairPreview();
};

}

#endif
