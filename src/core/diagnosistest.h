#ifndef DVIEWDIAGNOSISTEST_H
#define DVIEWDIAGNOSISTEST_H

#include "diagnosistestresult.h"
#include <QObject>

namespace dview {

class DiagnosisTest : public QObject {
public:
    
    virtual ~DiagnosisTest(){}
    
    virtual DiagnosisTestResult run() = 0;
    
    virtual QString getDescription() const = 0;
protected:
    
    DiagnosisTest(QObject *parent = 0) : QObject(parent){}
};

}

#endif
