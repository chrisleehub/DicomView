// note: reviewed
﻿#ifndef DVIEWPATIENTFILLER_H
#define DVIEWPATIENTFILLER_H

#include <QObject>

#include "dicomsource.h"

namespace dview {

class DICOMTagReader;
class Patient;
class PatientFillerInput;
class PatientFillerStep;

 
                                                                                                                                  
  
                                                                                                                                                         
                                                                                                                   
  
                                                                                   
  
class PatientFiller : public QObject {

    Q_OBJECT

public:
    PatientFiller(DICOMSource dicomSource = DICOMSource(), QObject *parent = 0);
    virtual ~PatientFiller();

public slots:
    
    void processDICOMFile(const DICOMTagReader *dicomTagReader);

    
    
    void finishFilesProcessing();

    
    QList<Patient*> processFiles(const QStringList &files);

signals:
    
    void progress(int numberOfProcessedFiles);

    
    
    void patientProcessed(Patient *patient);

private:
    
    void createSteps();

    
    void processCurrentFile();

private:
    
    bool m_dicomMode;

    
    QList<PatientFillerStep*> m_firstStageSteps;
    
    QList<PatientFillerStep*> m_secondStageSteps;

    
    
    PatientFillerInput *m_patientFillerInput;

    
    int m_numberOfProcessedFiles;

};

}

#endif
