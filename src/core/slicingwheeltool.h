#ifndef DVIEWSLICINGWHEELTOOL_H
#define DVIEWSLICINGWHEELTOOL_H

#include "slicingtool.h"

class QTimer;

namespace dview {

 
                                                                               

                                                                       

                                                                                                                                                                 
                           

                                                       
                          
                                 

                                                                                                                                                            
        

                                                                                                                                                                
                                                                                                                        

                                                                                               
                                                   
                                                                        
                                                                                                          

                                                                               

                                                                                                                                        
  
class SlicingWheelTool : public SlicingTool {
Q_OBJECT
public:
    explicit SlicingWheelTool(QViewer *viewer, QObject *parent = nullptr);
    ~SlicingWheelTool() override;

    
    void handleEvent(unsigned long eventID) override;

public slots:
    
    void reassignAxes() override;
    
private slots:
    
    void resetTool();
    
private:
    
    
                                              
       
                                                                               
       
                                                                                                                          
       
                                                                                                                                                                                                                                                                                                                        
       
                        
                    
                         
       
                                                                       
      
    void onWheelMoved(int angleDelta);
                                                                         
                         
      
    void onCtrlPress();
    
    void onCtrlRelease();
    
    void onMiddleButtonPress();
    
    void onMiddleButtonRelease();
    
    
                                                                  
       
                                                             
                                                                         
                           
                                                                      
                                                         
       
                                                                                  
                                             
                                          
                                           
       
                                                                                                   
       
                                                                                                                                           
      
    void cursorIcon(double increment);
    
    void unsetCursorIcon();
    
                                      
       
                                                       
                                                                                                                
                                                                                                                 
       
                                                              
                                              
      
    double scroll(double increment);
                                                            
       
                                                             
                                                                                        
                                                                  
                                       
       
                                              
       
                                                
       
                                                                                                               
      
    void beginScroll();

private:
    QTimer* m_timer;

    
    int m_cursorIcon_lastIndex;
    
    static constexpr int CursorIconDontUpdate = -1;
    
    
    bool m_ignoreWheelMovement;
    bool m_ctrlPressed;
    bool m_middleButtonToggle;
    
    
    
    
    double m_increment;
    
    unsigned int m_currentAxis;
    
    bool m_scrollLoop;
    
    bool m_volumeScroll;
    
    
    static constexpr unsigned int MainAxis = 0;
    static constexpr unsigned int SecondaryAxis = 1;
};

}

#endif 
