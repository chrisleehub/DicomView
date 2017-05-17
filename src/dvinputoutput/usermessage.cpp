#include "usermessage.h"

#include "dicomviewerapplication.h"

namespace dview {

UserMessage::UserMessage()
{
}

UserMessage::~UserMessage()
{
}

QString UserMessage::getProblemPersistsAdvice()
{
    return QObject::tr("If the problem persists contact with an administrator");
}

QString UserMessage::getCloseWindowsAndTryAgainAdvice()
{
    return QObject::tr("Close all %1 windows and try again.").arg(ApplicationNameString);
}

} 
