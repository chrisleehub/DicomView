#include "translatelefttool.h"

#include <vtkCommand.h>

namespace dview {

TranslateLeftTool::TranslateLeftTool(QViewer *viewer, QObject *parent)
    : TranslateTool(viewer, parent)
{
    m_toolName = "TranslateLeftTool";
}

TranslateLeftTool::~TranslateLeftTool()
{
    endTranslate();
}

void TranslateLeftTool::handleEvent(unsigned long eventID)
{
    switch (eventID)
    {
        case vtkCommand::LeftButtonPressEvent:
            this->startTranslate();
            break;

        case vtkCommand::MouseMoveEvent:
            this->doTranslate();
            break;

        case vtkCommand::LeftButtonReleaseEvent:
            this->endTranslate();
            break;

        default:
            break;
    }
}

} 
