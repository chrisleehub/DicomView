#ifndef DVIEWCURSOR3DTOOL_H
#define DVIEWCURSOR3DTOOL_H

#include "tool.h"

namespace dview {

class Cursor3DToolData;
class Q2DViewer;
class DrawerCrossHair;
class SliceLocator;

 
                                           
   
class Cursor3DTool : public Tool {
Q_OBJECT
public:
    
    enum { None, Computing };

    explicit Cursor3DTool(QViewer *viewer, QObject *parent = nullptr);
    ~Cursor3DTool() override;

    void setToolData(ToolData *data) override;

    void handleEvent(long unsigned eventID) override;

    void setVisibility(bool visible);

private slots:
    
    void updateProjectedPoint();

    
    void updateFrameOfReference();

    
    
    void refreshReferenceViewerData();

    
    void updatePosition();

    
    void handleImageChange();

    
    void hideCursor();

private:
    
    void projectPoint();

    
    void initializePosition();

    
    void removePosition();

    
    void createNewCrossHair();

private:
    
    Cursor3DToolData *m_myData;

    
    Q2DViewer *m_2DViewer;

    
    QString m_myFrameOfReferenceUID;

    
    QString m_myInstanceUID;

    
    int m_state;

    
    DrawerCrossHair *m_crossHair;

    
    SliceLocator *m_sliceLocator;
};

}

#endif
