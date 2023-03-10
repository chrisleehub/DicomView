#ifndef DVIEWDIAGNOSISTESTRESULTWRITER_H
#define DVIEWDIAGNOSISTESTRESULTWRITER_H

#include "diagnosistestresult.h"

#include <QList>
#include <QPair>

class QIODevice;

namespace dview {

class DiagnosisTest;

 
                                                                                                                 
  
class DiagnosisTestResultWriter
{
public:
    
    void setInformations(QList<QPair<QString, QStringList>> informations);
    
    void setDiagnosisTests(QList<QPair<DiagnosisTest*, DiagnosisTestResult>> diagnosisTests);

    
    void write(const QString &pathFile) const;
    
    void write(QIODevice &ioDevice) const;

private:
    QList<QPair<QString, QStringList>> m_informations;
    QList<QPair<DiagnosisTest*, DiagnosisTestResult>> m_diagnosisTests;
};

}

#endif
