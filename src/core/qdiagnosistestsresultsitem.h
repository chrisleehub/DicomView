#ifndef DVIEW_QDIAGNOSISTESTSRESULTSITEM_H
#define DVIEW_QDIAGNOSISTESTSRESULTSITEM_H

#include "ui_qdiagnosistestsresultsitembase.h"

namespace dview {

class DiagnosisTest;
class DiagnosisTestResult;

class QDiagnosisTestsResultsItem : public QWidget, private Ui::QDiagnosisTestsResultsItemBase
{
    Q_OBJECT

public:
    QDiagnosisTestsResultsItem(const DiagnosisTest &test, const DiagnosisTestResult &result, QWidget *parent = nullptr);
    QDiagnosisTestsResultsItem(const QString &title, const QStringList &content, QWidget *parent = nullptr);

private:
    void init();

};

} 

#endif 
