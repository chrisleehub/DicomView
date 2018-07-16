#ifndef DVIEWMAGICROITOOL_H
#define DVIEWMAGICROITOOL_H

#include "roitool.h"

#include <QVector>

namespace dview {

class Q2DViewer;
class Volume;
class DrawerText;
class DrawerPolygon;
class VolumePixelData;
class VoxelIndex;

 
                                                                  
 
class MagicROITool : public ROITool {
Q_OBJECT
public:
    
    
    enum { LeftDown, Down, RightDown, Right, RightUp, Up, LeftUp, Left };
    
    enum { MoveRight, MoveLeft, MoveUp, MoveDown };

    explicit MagicROITool(QViewer *viewer, QObject *parent = nullptr);
    ~MagicROITool() override;

    void handleEvent(unsigned long eventID) override;

protected:
    void setTextPosition(DrawerText *text) override;

private:
    
    SliceOrientedVolumePixelData getPixelData();

    
    void generateRegion();

    
    int getROIInputIndex() const;
    
    
    VoxelIndex getPickedPositionVoxelIndex();
    
    
    void computeLevelRange();

    
    void computeRegionMask();

    
    
    
    void doMovement(int &a, int &b, int movement);

    
    
    
    void undoMovement(int &a, int &b, int movement);

    
    void computePolygon();

    
    void getNextIndex(int direction, int x, int y, int &nextX, int &nextY);
    int getNextDirection(int direction);
    int getInverseDirection(int direction);
    void addPoint(int direction, int x, int y);
    bool isLoopReached();

    
    double getStandardDeviation();

    
    void startRegion();

    
    void endRegion();

    
    void modifyRegionByFactor();

    
    void computeMaskBounds();

    
    double getVoxelValue(const VoxelIndex &index);

    
    void deleteTemporalRepresentation();

    
    int getMaskVectorIndex(int x, int y) const;

    
    bool getMaskValue(int x, int y) const;

private slots:
    
    void initialize();

    
    void restartRegion();

private:
    
    enum State { Ready, Drawing };

    
    static const int MagicSize;
    static const double InitialMagicFactor;

    double m_magicFactor;

    
    QVector<bool> m_mask;

    
    int m_minX, m_maxX, m_minY, m_maxY;
    
    
    double m_lowerLevel;
    double m_upperLevel;

    
    double m_pickedPosition[3];

    
    QPointer<DrawerPolygon> m_filledRoiPolygon;

    
    QPoint m_pickedPositionInDisplayCoordinates;

    
    int m_inputIndex;

    
    State m_state;
};

}

#endif
