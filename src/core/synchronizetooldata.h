#ifndef DVIEWSYNCHRONIZETOOLDATA_H
#define DVIEWSYNCHRONIZETOOLDATA_H

#include "tooldata.h"

namespace dview {

 
                                                              
   
class SynchronizeToolData : public ToolData {
Q_OBJECT
public:
    SynchronizeToolData();
    ~SynchronizeToolData();

    
    double getIncrement();

    
    QString getIncrementView();

public slots:
    
    void setIncrement(double value, QString view);

signals:
    
    void sliceChanged();

private:
    
    double m_increment;

    
    QString m_incrementView;
};

}

#endif
