
#ifndef DVIEWDELETEOLDSTUDIESTHREAD_H
#define DVIEWDELETEOLDSTUDIESTHREAD_H

#include <QThread>

#include "localdatabasemanager.h"

namespace dview {

 
                                                                
   
class QDeleteOldStudiesThread : public QThread {
Q_OBJECT

public:
    
    QDeleteOldStudiesThread(QObject *parent = 0);

    
    void deleteOldStudies();

    
    LocalDatabaseManager::LastError getLastError();

signals:
    
    void finished();

private:
    
    void run();

    LocalDatabaseManager::LastError m_lastError;

};

}

#endif
