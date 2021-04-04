#ifndef DVIEWUSERMESSAGE_H
#define DVIEWUSERMESSAGE_H

#include <QString>

namespace dview {

 
                                                                              
  
class UserMessage {
public:
    UserMessage();
    ~UserMessage();

    static QString getProblemPersistsAdvice();

    static QString getCloseWindowsAndTryAgainAdvice();
};

} 

#endif
