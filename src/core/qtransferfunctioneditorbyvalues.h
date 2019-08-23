#ifndef DVIEWQTRANSFERFUNCTIONEDITORBYVALUES_H
#define DVIEWQTRANSFERFUNCTIONEDITORBYVALUES_H

#include "qtransferfunctioneditor.h"
#include "ui_qtransferfunctioneditorbyvaluesbase.h"

#include "transferfunction.h"

namespace dview {

class QTransferFunctionIntervalEditor;

 
                                                        

                                                                                               
                                                                                                    
                                                                                                   
                                                                                                    
                                                                                                
            

                                                                
   
class QTransferFunctionEditorByValues : public QTransferFunctionEditor, private ::Ui::QTransferFunctionEditorByValuesBase {
Q_OBJECT

public:
    
    QTransferFunctionEditorByValues(QWidget *parent = 0);
    virtual ~QTransferFunctionEditorByValues();

    
    void setMinimum(int minimum) override;
    
    void setMaximum(int maximum) override;

    
    virtual void setTransferFunction(const TransferFunction &transferFunction);
    
    virtual const TransferFunction& getTransferFunction() const;

public slots:
    
    void addInterval();
    
    void removeInterval();

private:
    
    QTransferFunctionIntervalEditor* addIntervalAndReturnIt();

private slots:
    
    void markAsChanged();

private:
    
    QWidget *m_intervalEditorsWidget;
    
    QVBoxLayout *m_intervalEditorsLayout;

    
    unsigned int m_numberOfIntervals;

    
    
    mutable TransferFunction m_transferFunction;

    
    
    mutable bool m_changed;

};

}

#endif
