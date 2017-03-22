#ifndef DVIEWSCREENLAYOUT_H
#define DVIEWSCREENLAYOUT_H

#include <QList>
#include <QRect>

#include "screen.h"

namespace dview {

 
                                                      
  
class ScreenLayout {
public:
    ScreenLayout();
    ~ScreenLayout();

    
    
    
    bool addScreen(const Screen &screen);

    
    int getNumberOfScreens() const;
    
    
    void clear();
    
    
    Screen getScreen(int screenID) const;

    
    int getPrimaryScreenID() const;
    
    
    
    int getScreenOnTheRightOf(int screenID) const;
    int getScreenOnTheLeftOf(int screenID) const;

    
    
    int getPreviousScreenOf(int screenID) const;
    int getNextScreenOf(int screenID) const;

private:
    
    int getIndexOfScreen(int screenID) const;

private:
    
    static const int SamePositionThreshold;
    
    
    QList<Screen> m_screens;
};

} 

#endif
