#ifndef DVIEWQTRANSFERFUNCTIONINTERVALEDITOR_H
#define DVIEWQTRANSFERFUNCTIONINTERVALEDITOR_H

#include "ui_qtransferfunctionintervaleditorbase.h"

namespace dview {

 
                                                                    
                                                               

                                                                          
                                                                         
                                                                              
                                                                           
                                                                                 
                                                           

                                                                                 
                                                                             
                                               

                                                                         
                                                                           
                                                                                 
            

                                                                               
                                                      

                                                                
   
class QTransferFunctionIntervalEditor : public QWidget, public Ui::QTransferFunctionIntervalEditorBase {
Q_OBJECT

public:
    
    QTransferFunctionIntervalEditor(QWidget *parent = 0);
    
    QTransferFunctionIntervalEditor(int maximum, QWidget *parent = 0);
    virtual ~QTransferFunctionIntervalEditor();

    
    int minimum() const;
    
    void setMinimum(int minimum);

    
    int maximum() const;
    
    void setMaximum(int maximum);

    
    void setIsFirst(bool isFirst);
    
    bool isFirst() const;
    
    void setIsLast(bool isLast);
    
    bool isLast() const;
    
    bool isInterval() const;

    
    void setStart(int start);
    
    int start() const;
    
    void setEnd(int end);
    
    int end() const;
    
    void setColor(QColor color);
    
    const QColor& color() const;

public slots:
    
    void setIsInterval(bool isInterval);
    
    void setPreviousEnd(int previousEnd);
    
    void setNextStart(int nextStart);

signals:
    
    void startChanged(int start);
    
    void endChanged(int end);
    
    void colorChanged(const QColor &color);

private:
    
    void firstAndLast();

private slots:
    
    void isIntervalToggled(bool checked);
    
    void adjustWithNewStart(int start);
    
    void adjustWithNewEnd(int end);
    
    void selectColor();

private:
    
    int m_minimum;
    
    int m_maximum;
    
    bool m_isFirst, m_isLast;

};

}

#endif
