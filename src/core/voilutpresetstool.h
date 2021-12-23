#ifndef DVIEWVOILUTPRESETSTOOL_H
#define DVIEWVOILUTPRESETSTOOL_H

#include "tool.h"

#include <QStringList>
#include <QMap>

namespace dview {

class Q2DViewer;
class VoiLutPresetsToolData;

 
                                              
   
class VoiLutPresetsTool : public Tool {
Q_OBJECT
public:
    explicit VoiLutPresetsTool(QViewer *viewer, QObject *parent = nullptr);
    ~VoiLutPresetsTool() override;

    void handleEvent(unsigned long eventID) override;

    
    int getNumberOfPresets() const;

    void setToolData(ToolData *toolData) override;

private:
    
    
    void applyPreset(char key);

private slots:
    
    void updateVoiLutData();

private:
    
    VoiLutPresetsToolData *m_myToolData;

    
    QStringList m_standardPresets;

    
    QStringList m_defaultPresets;

    
    int m_defaultPresetsIndex;

    
    QMap <char, int> m_characterIndexMap;
};

}

#endif
