#ifndef DVIEWSIGNALTOSYNCACTIONMAPPER_H
#define DVIEWSIGNALTOSYNCACTIONMAPPER_H

#include <QObject>

namespace dview {

class QViewer;
class SyncAction;

 
                                                                              
                                                                                                             
                                                                                                                                         
                                                        
                                                                   
  
class SignalToSyncActionMapper : public QObject {
Q_OBJECT
public:
    SignalToSyncActionMapper(QObject *parent = 0);
    ~SignalToSyncActionMapper();

    
    void setViewer(QViewer *viewer);

    
    virtual void mapProperty() = 0;

signals:
    
    void actionMapped(SyncAction*);

protected:
    
    virtual void mapSignal() = 0;

    
    virtual void unmapSignal() = 0;

protected:
    
    QViewer *m_viewer;

    
    SyncAction *m_mappedSyncAction;
};

} 

#endif
