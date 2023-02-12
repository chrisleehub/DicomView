#ifndef DVIEWSLICINGKEYBOARDTOOL_H
#define DVIEWSLICINGKEYBOARDTOOL_H

#include "slicingtool.h"

class QTimer;

namespace dview {

 
                                       

                                                            

     
                      
                     
                                                                     
              
                         
             
                        
            
                       
              
                       
                          
                          
               
                       
              
                       
                          
                                                                                                                           
           
                                                        
            
                                                            

                                                                                                      

                                                                                                                                          
  
class SlicingKeyboardTool : public SlicingTool {
Q_OBJECT
public:
    explicit SlicingKeyboardTool(QViewer *viewer, QObject *parent = nullptr);
    ~SlicingKeyboardTool() override;
    
    
    void handleEvent(unsigned long eventID) override;
    
public slots:
    
    void reassignAxes() override;
    
private slots:
                                            
       
                                                                                                                                                                   
       
                                              
      
    void processAccumulation();

private:
    
    
    
    
    
    
    void onHomePress();
    
    void onEndPress();
    void onUpPress();
    void onDownPress();
    void onLeftPress();
    void onRightPress();
    void onPlusPress();
    void onMinusPress();
    
    
                                                 
       
                                                                                                 
                                                                                                                                                                                             
       
                                                                                                       
       
                                                 
      
    double scroll(double increment, unsigned int axis = MainAxis, bool scrollLoopEnabled = false, bool volumeScrollEnabled = false);

private:
    QTimer* m_timer;
    
    
    struct { int up, down, left, right, plus, minus; } m_keyAccumulator;
    
    static constexpr unsigned int MainAxis = 0;
    static constexpr unsigned int SecondaryAxis = 1;
};

}

#endif 
