#ifndef DVIEWDRAWER_H
#define DVIEWDRAWER_H

#include <QObject>
#include <QMultiMap>
#include <QSet>

#include "q2dviewer.h"

namespace dview {

class DrawerPrimitive;

 
                                                                                        
   
class Drawer : public QObject {
Q_OBJECT
public:
    Drawer(Q2DViewer *viewer, QObject *parent = 0);
    ~Drawer();

    
    
    
    
    void draw(DrawerPrimitive *primitive, const OrthogonalPlane &plane, int slice);

    
    
    void draw(DrawerPrimitive *primitive);

    
    void clearViewer();

    
    
    
    void addToGroup(DrawerPrimitive *primitive, const QString &groupName);

    
    
    void disableGroup(const QString &groupName);

    
    
    
    void enableGroup(const QString &groupName);

    
    
    
    DrawerPrimitive* getNearestErasablePrimitiveToPoint(double point[3], const OrthogonalPlane &view, int slice, double closestPoint[3]);

    
    void erasePrimitivesInsideBounds(double bounds[6], const OrthogonalPlane &view, int slice);

    
    int getNumberOfDrawnPrimitives();

public slots:
    
    
    
    void erasePrimitive(DrawerPrimitive *primitive);

    
    void removeAllPrimitives();

private:
    
    
    
    void hide(const OrthogonalPlane &plane, int slice);
    void show(const OrthogonalPlane &plane, int slice);

    
    bool isPrimitiveInside(DrawerPrimitive *primitive, const OrthogonalPlane &view, double bounds[6]);

    
    
    bool erasePrimitiveFromContainer(DrawerPrimitive *primitive, QMultiMap<int, DrawerPrimitive*> &primitiveContainer);

    
    void renderPrimitive(DrawerPrimitive *primitive);

private slots:
    
    void refresh();

private:
    
    Q2DViewer *m_2DViewer;

    
    QMultiMap<int, DrawerPrimitive*> m_XYPlanePrimitives;
    QMultiMap<int, DrawerPrimitive*> m_YZPlanePrimitives;
    QMultiMap<int, DrawerPrimitive*> m_XZPlanePrimitives;
    QList<DrawerPrimitive*> m_top2DPlanePrimitives;

    
    
    OrthogonalPlane m_currentPlane;
    int m_currentSlice;

    
    QMultiMap<QString, DrawerPrimitive*> m_primitiveGroups;

    
    QSet<DrawerPrimitive*> m_disabledPrimitives;
};

}

#endif
