#ifndef DVIEWSCREENMANAGER_H
#define DVIEWSCREENMANAGER_H

#include "dynamicmatrix.h"
#include "screenlayout.h"

class QWidget;
class QRect;

namespace dview {

 
                                                                                                                         
                                                    
                                                                                                   
                                                                                                                           
   
class ScreenManager {
public:
    
    ScreenManager();
    
    
    ScreenLayout getScreenLayout() const;
    
    
    void maximize(QWidget *window);
    
    bool isMaximizedToMultipleScreens(QWidget *window);
    
    void moveToDesktop(QWidget *window, int idDesktop);
    
    void moveToPreviousDesktop(QWidget *window);
    
    void moveToNextDesktop(QWidget *window);

    
    void restoreFromMinimized(QWidget *window);
    
    
    int getScreenID(QWidget *window) const;
    int getScreenID(const QPoint &point) const;

    
    
    
    DynamicMatrix computeScreenMatrix(QWidget *window) const;

private:
    
    void setupCurrentScreenLayout();
    
    
    bool doesItFitInto(QWidget *window, int IdDesktop);
    
    
    void fitInto(QWidget *window, int IdDesktop);

    
    
    QPoint getTopLeft(const DynamicMatrix &dynamicMatrix) const;
    
    
    QPoint getBottomRight(const DynamicMatrix &dynamicMatrix) const;

    
    
    QRect getGeometryToMaximizeToMulipleScreens(QWidget *window);

private:
    
    ScreenLayout m_screenLayout;
};

} 

#endif 
