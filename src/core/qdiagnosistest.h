#ifndef DVIEWQDIAGNOSISTEST_H
#define DVIEWQDIAGNOSISTEST_H

#include "ui_qdiagnosistestbase.h"

#include <QList>
#include <QPair>

#include "diagnosistestresult.h"

class QThread;

namespace dview {

class DiagnosisTest;
class RunDiagnosisTest;

 
                                                                                        
  
class QDiagnosisTest : public QDialog, private Ui::QDiagnosisTestBase {
Q_OBJECT
public:
    QDiagnosisTest(QWidget *parent = 0);

    ~QDiagnosisTest();

    
    void execAndRunDiagnosisTest();

signals:
    void start();

private slots:
    
    void runDiagnosisTest();

    
    void updateRunningDiagnosisTestProgress(DiagnosisTest *diagnosisTest);

    
    void finishedRunningDiagnosisTest();

    
    void viewTestsLabelClicked();

    
    
    void fillDiagnosisTestsResultTable();

    
    void saveDiagnosisTestResultsAsFile();

private:
    
    void createConnections();

    
    void updateWidgetToRunDiagnosisTest();

    
    void addDiagnosisTestResultToTable(DiagnosisTest *diagnosisTest, DiagnosisTestResult diagnosisTestResult);

    
    bool allDiagnosisTestResultAreOk();

    
    void groupDiagnosisTestFromRunDiagnosisTestByState();

    
    QList<DiagnosisTest*> getDiagnosisTestsToRun() const;

private:
    
    class ScrollBarEventFilter : public QObject
    {   
    public:
        explicit ScrollBarEventFilter(QDiagnosisTest *parent);

    protected:
        bool eventFilter(QObject *watched, QEvent *event) override;

    private:
        QDiagnosisTest *m_diagnosisTest;

    };

private:
    RunDiagnosisTest *m_runDiagnosisTest;
    QThread *m_threadRunningDiagnosisTest;

    QList<QPair<QString, QStringList>> m_informationItems;
    QList<QPair<DiagnosisTest*, DiagnosisTestResult> > m_errorExecutedDiagnosisTests;
    QList<QPair<DiagnosisTest*, DiagnosisTestResult> > m_okExecutedDiagnosisTests;
    QList<QPair<DiagnosisTest*, DiagnosisTestResult> > m_warningExecutedDiagnosisTests;

};

}

#endif
