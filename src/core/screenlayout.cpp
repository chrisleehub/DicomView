#include "screenlayout.h"

#include <QDesktopWidget>
#include <QApplication>

namespace dview {

const int ScreenLayout::SamePositionThreshold = 5;

ScreenLayout::ScreenLayout()
{
}

ScreenLayout::~ScreenLayout()
{
}

bool ScreenLayout::addScreen(const Screen &screen)
{
    if (screen.getID() <= Screen::NullScreenID)
    {
        return false;
    }
    
    bool success = true;
    int numberOfScreens = getNumberOfScreens();
    int i = 0;
    while (i < numberOfScreens && success)
    {
        success = m_screens.at(i).getID() != screen.getID() && !(m_screens.at(i).isPrimary() && screen.isPrimary());
        ++i;
    }

    if (success)
    {
        m_screens << screen;
    }
    
    return success;
}

int ScreenLayout::getNumberOfScreens() const
{
    return m_screens.count();
}

void ScreenLayout::clear()
{
    m_screens.clear();
}

Screen ScreenLayout::getScreen(int screenID) const
{
    Screen screen;
    
    int index = getIndexOfScreen(screenID);
    if (index > -1)
    {
        screen = m_screens.at(index);
    }

    return screen;
}

int ScreenLayout::getPrimaryScreenID() const
{
    int id = -1;
    bool found = false;
    int numberOfScreens = getNumberOfScreens();
    int i = 0;
    while (i < numberOfScreens && !found)
    {
        if (m_screens.at(i).isPrimary())
        {
            id = m_screens.at(i).getID();
            found = true;
        }
        ++i;
    }

    return id;
}

int ScreenLayout::getScreenOnTheRightOf(int screenID) const
{
    int rightScreenID = Screen::NullScreenID;
    Screen screen = getScreen(screenID);
    Screen screenToCompare;
    
    for (int i = 0; i < getNumberOfScreens(); ++i)
    {
        screenToCompare = getScreen(i);
        
        if (screenToCompare.isOnRight(screen) && !screenToCompare.isOver(screen) && !screenToCompare.isUnder(screen))
        {
            
            if (rightScreenID == Screen::NullScreenID)
            {
                rightScreenID = i;
            }
            
            
            else if (screenToCompare.isOnLeft(getScreen(rightScreenID)))
            {
                rightScreenID = i;
            }
        }
    }

    return rightScreenID;
}

int ScreenLayout::getScreenOnTheLeftOf(int screenID) const
{
    int leftScreenID = Screen::NullScreenID;
    Screen screen = getScreen(screenID);
    Screen screenToCompare;
    
    for (int i = 0; i < getNumberOfScreens(); ++i)
    {
        screenToCompare = getScreen(i);
        
        if (screenToCompare.isOnLeft(screen) && !screenToCompare.isOver(screen) && !screenToCompare.isUnder(screen))
        {
            
            if (leftScreenID == Screen::NullScreenID)
            {
                leftScreenID = i;
            }
            
            
            else if (screenToCompare.isOnRight(getScreen(leftScreenID)))
            {
                leftScreenID = i;
            }
        }
    }

    return leftScreenID;
}

int ScreenLayout::getPreviousScreenOf(int screenID) const
{
    if (getIndexOfScreen(screenID) < 0)
    {
        return -1;
    }
    
    Screen currentScreen = getScreen(screenID);

    int previousScreenID = getScreenOnTheLeftOf(screenID);
    
    if (previousScreenID == -1)
    {
        Screen screen;
        for (int i = 0; i < getNumberOfScreens(); i++)
        {
            screen = getScreen(i);
            if (screen.isHigher(currentScreen))
            {
                
                if (previousScreenID == -1)
                {
                    previousScreenID = i;
                }
                
                else if (screen.isOnRight(getScreen(previousScreenID)))
                {
                    previousScreenID = i;
                }
            }
        }
    }

    
    if (previousScreenID == -1)
    {
        Screen screen;
        
        previousScreenID = 0;
        for (int i = 1; i < getNumberOfScreens(); i++)
        {
            screen = getScreen(i);
            
            if (screen.isUnder(getScreen(previousScreenID)))
            {
                previousScreenID = i;
            }
            
            else
            {
                Screen previousScreen = getScreen(previousScreenID);
                if (!screen.isOver(previousScreen) && screen.isMoreToTheRight(previousScreen))
                {
                    previousScreenID = i;
                }
            }
        }
    }

    return previousScreenID;
}

int ScreenLayout::getNextScreenOf(int screenID) const
{
    if (getIndexOfScreen(screenID) < 0)
    {
        return -1;
    }
    
    Screen currentScreen = getScreen(screenID);

    
    int nextScreenID = getScreenOnTheRightOf(screenID);
    
    
    if (nextScreenID == -1)
    {
        Screen screen;
        for (int i = 0; i < getNumberOfScreens(); i++)
        {
            screen = getScreen(i);
            if (screen.isLower(currentScreen))
            {
                
                if (nextScreenID == -1)
                {
                    nextScreenID = i;
                }
                
                else if (screen.isOnLeft(getScreen(nextScreenID)))
                {
                    nextScreenID = i;
                }
            }
        }
    }

    
    if (nextScreenID == -1)
    {
        Screen screen;
        
        nextScreenID = 0;
        for (int i = 1; i < getNumberOfScreens(); i++)
        {
            screen = getScreen(i);
            
            if (screen.isOver(getScreen(nextScreenID)))
            {
                nextScreenID = i;
            }
            
            else
            {
                Screen nextScreen = getScreen(nextScreenID);
                if (!screen.isUnder(nextScreen) && screen.isMoreToTheLeft(nextScreen))
                {
                    nextScreenID = i;
                }
            }
        }
    }

    return nextScreenID;
}

int ScreenLayout::getIndexOfScreen(int screenID) const
{
    int i = 0;
    int numberOfScreens = getNumberOfScreens();
    while (i < numberOfScreens)
    {
        if (m_screens.at(i).getID() == screenID)
        {
            return i;
        }
        ++i;
    }

    return -1;
}

} 
