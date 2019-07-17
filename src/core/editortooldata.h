#ifndef DVIEWEDITORTOOLDATA_H
#define DVIEWEDITORTOOLDATA_H

#include "tooldata.h"

namespace dview {

class EditorToolData : public ToolData {
Q_OBJECT
public:
    EditorToolData(QObject *parent = 0);
    ~EditorToolData();

    void setVolumeVoxels(int vol);

    int getVolumeVoxels();

private:
    
    int m_volumeCont;

};

}

#endif
