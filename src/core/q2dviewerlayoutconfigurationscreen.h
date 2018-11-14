#ifndef DVIEWQ2DVIEWERLAYOUTCONFIGURATIONSCREEN_H
#define DVIEWQ2DVIEWERLAYOUTCONFIGURATIONSCREEN_H

#include "ui_q2dviewerlayoutconfigurationscreenbase.h"

namespace dview {

 
                                                    
  
class Q2DViewerLayoutConfigurationScreen : public QWidget, private Ui::Q2DViewerLayoutConfigurationScreenBase {
Q_OBJECT
public:
    Q2DViewerLayoutConfigurationScreen(QWidget *parent = 0);
    ~Q2DViewerLayoutConfigurationScreen();

private:
    
    void initialize();
};

} 

#endif
