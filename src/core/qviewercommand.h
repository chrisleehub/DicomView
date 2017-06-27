#ifndef DVIEWQVIEWERCOMMAND_H
#define DVIEWQVIEWERCOMMAND_H

#include <QObject>

namespace dview {

 
                                                                                             
                                                                     

                                                                                                         
                                                                                                            
                                                                   
   

class QViewerCommand : public QObject {
Q_OBJECT
public:
    virtual ~QViewerCommand();

public slots:
    virtual void execute() = 0;

protected:
    
    
    QViewerCommand(QObject *parent = 0);
};

} 

#endif 
