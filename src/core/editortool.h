#ifndef DVIEWEDITORTOOL_H
#define DVIEWEDITORTOOL_H

#include "tool.h"

class vtkActor;

namespace dview {

class Q2DViewer;
class Volume;
class EditorToolData;

 
                                                                  
   
class EditorTool : public Tool {
Q_OBJECT
public:
    
    enum { NoEditor, Paint, Erase, EraseSlice, EraseRegion };

    explicit EditorTool(QViewer *viewer, QObject *parent = nullptr);
    ~EditorTool() override;

    void handleEvent(unsigned long eventID) override;

    
    ToolData* getToolData() const override;

private:
    
    
    void setPaintCursor();

    
    void setErase();

    
    void setPaint();

    
    void setEraseSlice();

    
    void setEraseRegion();

    
    void setEditorPoint();

    
    void eraseMask();

    
    void paintMask();

    
    void eraseSliceMask();

    
    void eraseRegionMask();

    
    
    void eraseRegionMaskRecursive(int a, int b, int c);

    
    void decreaseState();

    
    void increaseState();

    
    void increaseEditorSize();

    
    void decreaseEditorSize();

private slots:
    
    void initialize();

private:
    
    Q2DViewer *m_2DViewer;

    
    
    int m_editorState;

    
    int m_editorSize;

    vtkActor *m_squareActor;

    
    int m_volumeCont;
    EditorToolData* m_myData;
    int m_insideValue;
    int m_outsideValue;
    bool m_isLeftButtonPressed;

};

}

#endif
