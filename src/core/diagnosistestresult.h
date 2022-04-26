#ifndef DVIEWDIAGNOSISTESTRESULT_H
#define DVIEWDIAGNOSISTESTRESULT_H

#include "diagnosistestproblem.h"
#include <QList>

namespace dview {

class DiagnosisTestResult {
public:
    
    
    enum DiagnosisTestResultState { Ok, Warning, Error };

    DiagnosisTestResult();
    ~DiagnosisTestResult();

    
    DiagnosisTestResultState getState() const;
    
    void addError(const DiagnosisTestProblem &problem);
    
    void addWarning(const DiagnosisTestProblem &problem);

    
    QList<DiagnosisTestProblem> getErrors() const;
    
    QList<DiagnosisTestProblem> getWarnings() const;

private:
    
    QList<DiagnosisTestProblem> m_errors;
    
    QList<DiagnosisTestProblem> m_warnings;
};

}

#endif
