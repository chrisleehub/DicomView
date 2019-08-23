#ifndef DVIEWVOILUTPRESETSTOOLDATA_H
#define DVIEWVOILUTPRESETSTOOLDATA_H

#include "tooldata.h"

#include "voilut.h"

#include <QMap>

namespace dview {

 
                                                                   
                                                                                
                                                                                                
                                                                                                   
                                  
               

                                                                     
                                                                                                                                                       

                                                                                                                                     
                                                                                                          

                                                                                                                           
   
class VoiLutPresetsToolData : public ToolData {
Q_OBJECT
public:
    VoiLutPresetsToolData(QObject *parent = 0);
    ~VoiLutPresetsToolData();

    
    enum GroupsLabel { AutomaticPreset, FileDefined, StandardPresets, UserDefined, CustomPreset, Other };

    
    
    
    void addPreset(const VoiLut &preset, GroupsLabel group = Other);

    
    
    void removePreset(const VoiLut &preset);

    
    
    void removePresetsFromGroup(GroupsLabel group);

    
    bool containsPreset(const QString &description) const;

    
    
    VoiLut getFromDescription(const QString &description) const;

    
    
    GroupsLabel getGroup(const QString &description) const;

    
    
    
    
    QStringList getDescriptionsFromGroup(GroupsLabel group) const;

    QList<VoiLut> getPresetsFromGroup(GroupsLabel group) const;
    
    
    const VoiLut& getCurrentPreset() const;

    
    const QString& getCurrentPresetName() const;

    
    void updatePreset(const VoiLut &preset);

    
    static QString getCustomPresetName();

public slots:
    
    void setCustomVoiLut(VoiLut voiLut);

    
    void selectPreset(const QString &presetName);

    
    
    
    
    void setCurrentPreset(const VoiLut &preset);

signals:
    void presetAdded(VoiLut preset);
    void presetRemoved(VoiLut preset);

    
    void currentPresetChanged(VoiLut preset);

    
    void presetSelected(VoiLut preset);

private:
    
    void loadCustomWindowLevelPresets();

private slots:
    
    void updateCustomWindowLevels();

private:
    
    VoiLut m_currentPreset;

    
    QMap<QString, VoiLut> m_presetsByDescription;

    
    QMap<QString, GroupsLabel> m_groupsByDescription;

};

}

#endif
