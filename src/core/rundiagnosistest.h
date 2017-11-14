#ifndef DVIEWRUNDIAGNOSISTEST_H
#define DVIEWRUNDIAGNOSISTEST_H

#include <QObject>
#include <QList>
#include <QPair>

#include "diagnosistestresult.h"

namespace dview {

class DiagnosisTest;

 
                                                                                                                                                                                   
                                                  
   

class RunDiagnosisTest : public QObject {
Q_OBJECT

public:
    RunDiagnosisTest(QList<DiagnosisTest*> diagnosisTestToRun);

    
    QList<QPair<DiagnosisTest *,DiagnosisTestResult> > getRunTests();

    
    QList<DiagnosisTest *> getDiagnosisTestToRun() const;

public slots:
    
    void run();

signals:
    
    void runningDiagnosisTest(DiagnosisTest *);

    
    void finished();

private:
    QList<DiagnosisTest *> m_diagnosisTestsToRun;
    QList<QPair<DiagnosisTest *, DiagnosisTestResult> > m_executedDiagnosisTest;

};

#endif 

}
