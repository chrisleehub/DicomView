#include "screenmanager.h"
#include "dynamicmatrix.h"

#include <QGuiApplication>
#include <QScreen>
#include <QWidget>

namespace dview {

ScreenManager::ScreenManager()
{
    setupCurrentScreenLayout();
}

void ScreenManager::setupCurrentScreenLayout()
{
    m_screenLayout.clear();
    const QList<QScreen*> &qscreens = QGuiApplication::screens();

    for (int i = 0; i < qscreens.size(); i++)
    {
        Screen screen;
        screen.setID(i);
        screen.setGeometry(qscreens[i]->geometry());
        screen.setAvailableGeometry(qscreens[i]->availableGeometry());
        screen.setAsPrimary(qscreens[i] == QGuiApplication::primaryScreen());
        
        m_screenLayout.addScreen(screen);
    }
}

ScreenLayout ScreenManager::getScreenLayout() const
{
    return m_screenLayout;
}

void ScreenManager::maximize(QWidget *window)
{
    QRect geometryToMaximizeToMultipleScreens = getGeometryToMaximizeToMulipleScreens(window);

    if (!geometryToMaximizeToMultipleScreens.isNull())
    {
        window->setGeometry(geometryToMaximizeToMultipleScreens);
    }
    else
    {
        window->showMaximized();
    }
}

bool ScreenManager::isMaximizedToMultipleScreens(QWidget *window)
{
    if (window->isMinimized() || window->isMaximized() || window->isFullScreen())
    {
        return false;
    }

    int left1, top1, right1, bottom1, left2, top2, right2, bottom2;
    window->geometry().getCoords(&left1, &top1, &right1, &bottom1);
    getGeometryToMaximizeToMulipleScreens(window).getCoords(&left2, &top2, &right2, &bottom2);

    const int Tolerance = 32;

    return qAbs(left1 - left2) <= Tolerance && qAbs(top1 - top2) <= Tolerance && qAbs(right1 - right2) <= Tolerance && qAbs(bottom1 - bottom2) <= Tolerance;
}

void ScreenManager::moveToDesktop(QWidget *window, int idDesktop)
{
    
    bool fits = doesItFitInto(window, idDesktop);

    if (window->isMaximized())
    {
        
        
        
        int desktopIAm = getScreenID(window);
        if (idDesktop != desktopIAm)
        {
            window->showNormal();
            fitInto(window, idDesktop);
            window->showMaximized();
        }
    }
    else
    {
        fitInto(window, idDesktop);
        if (!fits)
        {
            window->showMaximized();
        }
    }
}

void ScreenManager::moveToPreviousDesktop(QWidget *window)
{
    int desktopIAm = getScreenID(window);
    int desktopIllBe = m_screenLayout.getPreviousScreenOf(desktopIAm);

    moveToDesktop(window, desktopIllBe);
}

void ScreenManager::moveToNextDesktop(QWidget *window)
{
    int desktopIAm = getScreenID(window);
    int desktopIllBe = m_screenLayout.getNextScreenOf(desktopIAm);

    moveToDesktop(window, desktopIllBe);
}

void ScreenManager::restoreFromMinimized(QWidget *window)
{
    
    
    
    window->setWindowState(window->windowState() & ~Qt::WindowMinimized | Qt::WindowActive);
}

int ScreenManager::getScreenID(QWidget *window) const
{
    return getScreenID(window->mapToGlobal(QPoint(window->width() / 2, window->height() / 2))); 
}

int ScreenManager::getScreenID(const QPoint &point) const
{
    return QGuiApplication::screens().indexOf(QGuiApplication::screenAt(point));
}

DynamicMatrix ScreenManager::computeScreenMatrix(QWidget *window) const
{
    int desktopIAm = getScreenID(window);

    
    DynamicMatrix dynamicMatrix;
    int indexLeft = 0;
    int indexRight = 0;
    int indexTop = 0;
    int indexBottom = 0;
    dynamicMatrix.setValue(0, 0, desktopIAm);
    int numberOfScreens = m_screenLayout.getNumberOfScreens();
    bool changes = true;
    Screen screen1;
    Screen screen2;
    while (changes)
    {
        changes = false;
        for (int i = 0; i < numberOfScreens; i++)
        {
            screen1 = m_screenLayout.getScreen(i);
            screen2 = m_screenLayout.getScreen(dynamicMatrix.getValue(0, indexLeft));
            if (screen1.isLeft(screen2))
            {
                dynamicMatrix.setValue(0, --indexLeft, i);
                changes = true;
            }
            else
            {
                screen2 = m_screenLayout.getScreen(dynamicMatrix.getValue(0, indexRight));
                if (screen1.isRight(screen2))
                {
                    dynamicMatrix.setValue(0, ++indexRight, i);
                    changes = true;
                }
            }
        }
    }
    
    changes = true;
    bool keepLookingUp = true;
    bool keepLookingDown = true;
    while (changes)
    {
        changes = false;
        
        QList<int> topRow;
        int index = indexLeft;
        
        bool rowFound = keepLookingUp;
        while (keepLookingUp && index <= indexRight)
        {
            bool found = false;
            int j = 0;
            while (j < numberOfScreens)
            {
                screen1 = m_screenLayout.getScreen(j);
                screen2 = m_screenLayout.getScreen(dynamicMatrix.getValue(indexTop, index));
                if (screen1.isTop(screen2))
                {
                    topRow.append(j);
                    found = true;
                    j = numberOfScreens;
                }
                j++;
            }
            if (found)
            {
                index++;
            }
            else
            {
                rowFound = false;
                keepLookingUp = false;
                index = indexRight + 1;
            }
        }
        
        if (rowFound)
        {
            indexTop++;
            for (int i = indexLeft, j = 0; i <= indexRight; i++, j++)
            {
                dynamicMatrix.setValue(indexTop, i, topRow[j]);
            }
            changes = true;
        }

        
        QList<int> bottomRow;
        index = indexLeft;
        
        rowFound = keepLookingDown;
        while (keepLookingDown && index <= indexRight)
        {
            bool found = false;
            int j = 0;
            while (j < numberOfScreens)
            {
                screen1 = m_screenLayout.getScreen(j);
                screen2 = m_screenLayout.getScreen(dynamicMatrix.getValue(indexBottom, index));
                if (screen1.isBottom(screen2))
                {
                    bottomRow.append(j);
                    found = true;
                    j = numberOfScreens;
                }
                j++;
            }
            if (found)
            {
                index++;
            }
            else
            {
                rowFound = false;
                keepLookingDown = false;
                index = indexRight + 1;
            }
        }
        
        if (rowFound)
        {
            indexBottom--;
            for (int i = indexLeft, j = 0; i <= indexRight; i++, j++)
            {
                dynamicMatrix.setValue(indexBottom, i, bottomRow[j]);
            }
            changes = true;
        }
    }

    return dynamicMatrix;
}

bool ScreenManager::doesItFitInto(QWidget *window, int IdDesktop)
{
    QRect newDesktopAvailableGeometry = m_screenLayout.getScreen(IdDesktop).getAvailableGeometry();

    
    return !(newDesktopAvailableGeometry.width() < window->minimumWidth() || newDesktopAvailableGeometry.height() < window->minimumHeight());
}

void ScreenManager::fitInto(QWidget *window, int IdDesktop)
{
    QRect newDesktopAvailableGeometry = m_screenLayout.getScreen(IdDesktop).getAvailableGeometry();
    int newDesktopWidth = newDesktopAvailableGeometry.width();
    int newDesktopHeight = newDesktopAvailableGeometry.height();

    int width = window->frameSize().width();
    int height = window->frameSize().height();
    int x = newDesktopAvailableGeometry.topLeft().x();
    int y = newDesktopAvailableGeometry.topLeft().y();

    
    QRect frameSize = window->frameGeometry();
    QRect windowSize = window->geometry();

    
    int topBorder = windowSize.top() - frameSize.top();
    int bottomBorder = frameSize.bottom() - windowSize.bottom();
    int leftBorder = windowSize.left() - frameSize.left();
    int rightBorder = frameSize.right() - windowSize.right();

    
    if (width > newDesktopWidth)
    {
        width = newDesktopWidth;
        x += leftBorder;
    }
    
    else
    {
        x = x + newDesktopWidth / 2 - width / 2 + leftBorder;
    }

    
    if (height > newDesktopHeight)
    {
        height = newDesktopHeight;
        y += topBorder;
    }
    
    else
    {
        y = y + newDesktopHeight / 2 - height / 2 + topBorder;
    }

    
    
    window->setGeometry(x,
                        y,
                        width - leftBorder - rightBorder,
                        height - topBorder - bottomBorder);
}

QPoint ScreenManager::getTopLeft(const DynamicMatrix &dynamicMatrix) const
{
    
    
    QList<int> screens = dynamicMatrix.getLeftColumn();
    int x = m_screenLayout.getScreen(screens[0]).getAvailableGeometry().left();
    for (int i = 1; i < screens.count(); i++)
    {
        x = std::max(x, m_screenLayout.getScreen(screens[i]).getAvailableGeometry().left());
    }
    
    screens = dynamicMatrix.getTopRow();
    int y = m_screenLayout.getScreen(screens[0]).getAvailableGeometry().top();
    for (int i = 1; i < screens.count(); i++)
    {
        y = std::max(y, m_screenLayout.getScreen(screens[i]).getAvailableGeometry().top());
    }

    return QPoint(x, y);
}

QPoint ScreenManager::getBottomRight(const DynamicMatrix &dynamicMatrix) const
{

    
    
    QList<int> screens = dynamicMatrix.getRightColumn();
    int x = m_screenLayout.getScreen(screens[0]).getAvailableGeometry().right();
    for (int i = 1; i < screens.count(); i++)
    {
        x = std::min(x, m_screenLayout.getScreen(screens[i]).getAvailableGeometry().right());
    }
    
    screens = dynamicMatrix.getBottomRow();
    int y = m_screenLayout.getScreen(screens[0]).getAvailableGeometry().bottom();
    for (int i = 1; i < screens.count(); i++)
    {
        y = std::min(y, m_screenLayout.getScreen(screens[i]).getAvailableGeometry().bottom());
    }

    
    
    
    return QPoint(x + 1, y + 1);
}

QRect ScreenManager::getGeometryToMaximizeToMulipleScreens(QWidget *window)
{
    DynamicMatrix dynamicMatrix = computeScreenMatrix(window);

    if (dynamicMatrix.isMaximizable())
    {
        if (window->isMaximized())
        {
            window->showNormal();
        }

        
        QRect frameSize = window->frameGeometry();
        QRect windowSize = window->geometry();

        
        int topBorder = windowSize.top() - frameSize.top();
        int bottomBorder = frameSize.bottom() - windowSize.bottom();
        int leftBorder = windowSize.left() - frameSize.left();
        int rightBorder = frameSize.right() - windowSize.right();

        
        QPoint topLeft = getTopLeft(dynamicMatrix);
        QPoint bottomRight = getBottomRight(dynamicMatrix);

        
        
        int x = topLeft.x() + leftBorder;
        int y = topLeft.y() + topBorder;
        
        int width = bottomRight.x() - x - rightBorder;
        
        int height = bottomRight.y() - y - bottomBorder;

        return QRect(x, y, width, height);
    }
    else
    {
        return QRect();
    }
}

} 
