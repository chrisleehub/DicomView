#ifndef DVIEWWINDOWLEVELTOOL_H
#define DVIEWWINDOWLEVELTOOL_H

#include <QPoint>

#include "tool.h"
#include "transferfunction.h"

namespace dview {

class QViewer;

class WindowLevelTool : public Tool {
Q_OBJECT
public:
    
    enum { None, WindowLevelling, Burning };

    explicit WindowLevelTool(QViewer *viewer, QObject *parent = nullptr);
    ~WindowLevelTool() override;

    void handleEvent(unsigned long eventID) override;

protected slots:
    
    void reset();

    
    void startWindowLevel();

    
    void doWindowLevel();

    
    void endWindowLevel();

    
    void updateWindowLevellingBehaviour();

private:
    
    void computeWindowLevelValues(double deltaX, double deltaY, double &window, double &level);
    
    
    
    void computeWindowLevelValuesWithFixedMinimumBehaviour(double deltaX, double &window, double &level);
    
    
    void computeWindowLevelValuesWithDefaultBehaviour(double deltaX, double deltaY, double &window, double &level);

protected:

    
    Q2DViewer *m_2DViewer;

    
    double m_initialWindow, m_initialLevel, m_currentWindow, m_currentLevel;
    
    TransferFunction m_initialLut;
    QPoint m_windowLevelStartPosition;
    QPoint m_windowLevelCurrentPosition;

    
    int m_state;

    
    enum WindowLevellingBehaviourType { Default, FixedMinimum };
    WindowLevellingBehaviourType m_windowLevellingBehaviour;
};

}

#endif
