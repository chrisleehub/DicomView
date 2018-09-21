#ifndef DVIEWDIAGNOSISTESTPROBLEM_H
#define DVIEWDIAGNOSISTESTPROBLEM_H

#include <QString>

namespace dview {

class DiagnosisTestProblem {
public:
    
    
    enum DiagnosisTestProblemState { Ok, Warning, Error, Invalid };

    DiagnosisTestProblem(DiagnosisTestProblemState state = Invalid, QString description = "", QString solution = "");
    ~DiagnosisTestProblem();

    
    DiagnosisTestProblemState getState() const;
    
    void setState(DiagnosisTestProblemState state);
    
    QString getDescription() const;
    
    void setDescription(const QString &description);
    
    QString getSolution() const;
    
    void setSolution(const QString &solution);

private:
    
    DiagnosisTestProblemState m_state;
    
    QString m_description;
    
    QString m_solution;
};

}

#endif
