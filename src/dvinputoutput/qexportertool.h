// note: reviewed
﻿#ifndef QEXPORTERTOOL_H
#define QEXPORTERTOOL_H

#include "ui_qexporterbase.h"
#include <QDialog>

class vtkImageData;

#include <vtkSmartPointer.h>

namespace dview {

class QViewer;
 
                                                                                                                              
                                                                                                      
                                                                         
   
class QExporterTool : public QDialog, private Ui::QExporterBase {
Q_OBJECT
public:
    
    QExporterTool(QViewer *viewer, QWidget *parent = 0);

    ~QExporterTool();

private:
    
    void createConnections();
    
    void initialize();
    
    vtkSmartPointer<vtkImageData> captureCurrentView();

    
    void generateCurrentPreview();
    void generate2DPreview(int slice, int phase);
    void generatePreview();

    
    bool canAllocateEnoughMemory();
    bool canAllocateEnoughMemory(int numberOfScreenshots);

private slots:
    
    void generateAndStoreNewSeries();

    
    void currentImageRadioButtonClicked();
    void allImagesRadioButtonClicked();
    void imageOfCurrentPhaseRadioButtonClicked();
    void phasesOfCurrentImageRadioButtonClicked();

private:
    
    QViewer *m_viewer;

};

}
#endif 
