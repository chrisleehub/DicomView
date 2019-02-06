#ifndef QDPICONFIGURATIONSCREEN_H
#define QDPICONFIGURATIONSCREEN_H

#include "ui_qdpiconfigurationscreenbase.h"

#include <QtGlobal>

namespace dview {

 
                                              

                                                                             
                                                                         
                            

                                          

                                                                   
                          

                                                                               
                               

                                               

  
class QDPIConfigurationScreen : public QWidget, private Ui::QDPIConfigurationScreenBase {
Q_OBJECT
public:
    
    
    
    
    explicit QDPIConfigurationScreen(QWidget *parent = 0);
    ~QDPIConfigurationScreen();

protected:
    
    
    
    
    
    
    void closeEvent(QCloseEvent *event);

private slots:
    void checkboxChanged(bool enabled);
    
    
    
    void factorChanged(int value);

private:
    qreal m_devToPixelRatio;
    qreal m_devDPI;

    
    qreal m_smallReference;
    qreal m_mediumReference;
    qreal m_largeReference;
    qreal m_fontReference;

    
    int m_factor;
    int m_initialFactor; 

};

} 

#endif
