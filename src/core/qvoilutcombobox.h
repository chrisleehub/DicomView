#ifndef DVIEWQVOILUTCOMBOBOX_H
#define DVIEWQVOILUTCOMBOBOX_H

#include <QComboBox>

namespace dview {


class QCustomWindowLevelDialog;
class VoiLutPresetsToolData;
class VoiLut;

 
                                                                                                 
   
class QVoiLutComboBox : public QComboBox {
Q_OBJECT
public:
    QVoiLutComboBox(QWidget *parent = 0);
    ~QVoiLutComboBox();

    
    
    void setPresetsData(VoiLutPresetsToolData *voiLutData);

    
    void clearPresets();

public slots:
    
    
    void selectPreset(const QString &preset);
    void selectPreset(const VoiLut &preset);

private slots:
    
    void addPreset(const VoiLut &preset);
    void removePreset(const VoiLut &preset);
    
    
    void setActiveVoiLut(const QString &text);

    
    void setCustomWindowLevel(double width, double center);

private:
    
    
    void removePreset(const QString &preset);
    
    
    void populateFromPresetsData();

    
    void disconnectPresetsData();

private:
    
    QCustomWindowLevelDialog *m_customWindowLevelDialog;

    
    VoiLutPresetsToolData *m_presetsData;

    
    QString m_currentSelectedPreset;
};

}

#endif
