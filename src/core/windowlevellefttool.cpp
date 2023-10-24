#include "windowlevellefttool.h"

#include <vtkCommand.h>

namespace dview {

WindowLevelLeftTool::WindowLevelLeftTool(QViewer *viewer, QObject *parent)
    : WindowLevelTool(viewer, parent)
{
    m_toolName = "WindowLevelLeftTool";
}

void WindowLevelLeftTool::handleEvent(unsigned long eventID)
{
    switch (eventID)
    {
        case vtkCommand::LeftButtonPressEvent:
            this->startWindowLevel();
            break;

        case vtkCommand::MouseMoveEvent:
            if (m_state != None)
            {
                this->doWindowLevel();
            }
            break;

        case vtkCommand::LeftButtonReleaseEvent:
            this->endWindowLevel();
            break;

        default:
            break;
    }
}

} 
