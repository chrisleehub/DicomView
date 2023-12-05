#ifndef DVIEWVOXELINFORMATIONTOOL_H
#define DVIEWVOXELINFORMATIONTOOL_H

#include "tool.h"
#include <QPointer>

namespace dview {

class QViewer;
class Q2DViewer;
class DrawerText;
class Volume;

 
                                                                                         
   
class VoxelInformationTool : public Tool {
Q_OBJECT
public:
    explicit VoxelInformationTool(QViewer *viewer, QObject *parent = nullptr);
    ~VoxelInformationTool() override;

    void handleEvent(unsigned long eventID) override;

private slots:
    
    
    void updateCaption();

    
    void createCaption();

private:
    
    QString computeVoxelValueOnInput(double worldCoordinate[3], int i);

    
    
    void computeCaptionAttachmentPointAndTextAlignment(double attachmentPoint[3], QString &horizontalJustification, QString &verticalJustification);

private:
    
    Q2DViewer *m_2DViewer;

    
    QPointer<DrawerText> m_caption;
};

}

#endif
