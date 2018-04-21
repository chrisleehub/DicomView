#ifndef DVIEWSLICINGMOUSETOOL_H
#define DVIEWSLICINGMOUSETOOL_H

#include "slicingtool.h"


#include <QPoint>

namespace dview {

 
                                                       

                                                                                                       

                                                                                                                                                                 
                                                                                                                                                               
         

                
                

              
              
                                                              
                         
                            
                                                     
                           
                            
                                                     

                                                                                                                                                                 
                      

                                                                                                                                                             
                                                                                                                                                           
                   

                   
                   
                                                                                                                                                               

                                                                                                                                                             
                                                                                   

                        
                        
                                                                                                                                                                 
                                                                                                         

                                                                                                                                                               
                                                                                                                              

                  

                
                
                                                                                                                                                                 
                                                   

                                   

                
                
                        
                                                                                        
                                                  
                                                                        

            
            
                                                                                                                                            

                      
                      

                                                          
                
                          
                  

                                                                                 
                   
                                     
                                            
                                                       
                                                                
                                           
                                                                
                                             
                                                               
                                             
                                                                 
                                           
                                  
                       
                             
                         
                                     
                                                                             
                        
                                                                       
                     
                         
                                     
                                      
                                         

                                                                                                                                                             
                                           

                                                                                         

         
         

                                                                                                                                              

     
                                                                         
        

                        
                                                                                                         
                                         
                                                                                                                                            

             

                
                
                                                                                                                                                              
                                                                               

                                                                                                                                                   
                                                                              
                                                                                                              
                                                                                                              

                  

                   
                   
                                                                                                                                                            
                                                                                                 

                                                                                                                                                          
                                                                            

                         

            
            
                                                      
                                
                             
                    
                                                               
                                                  

                                                                           
                                      
                                   
                                    
                                                         

                                                                                            

                                                                                                                                    

                                                                                                                                                               
                                        

                 

 
class SlicingMouseTool : public SlicingTool {
Q_OBJECT
public:
    explicit SlicingMouseTool(QViewer *viewer, QObject *parent = nullptr);
    ~SlicingMouseTool() override;
    
                                                     
       
                                                                                                                                                                                                                     
      
    void handleEvent(unsigned long eventID) override;
    
public slots:
    
    void reassignAxes() override;

protected:
    
    enum class Direction {Undefined, Vertical, Horizontal};
   
private:
    
    void readConfiguration();
    
    
    
    
    void onMousePress(const QPoint &position);
                                                                
       
                                                     
      
    void onMouseMove(const QPoint &position);
    
    void onMouseRelease(const QPoint &position);
    
    
                                                                  
       
                                                         
       
                                                                                                                                                                
                                              
                            
                            
     
    void cursorIcon(const QPoint &currentPosition);
    
    void beginCursorIcon(const QPoint &startPosition);
    
    void unsetCursorIcon();
    
                                      
       
                                                         
       
                                                              
                                                                                             
                                                                         
      
    double scroll(const QPoint& currentPosition);
                                                            
       
                                                                            
       
                                                                                                                     
       
                                                 
      
    void beginScroll(const QPoint& startPosition);
    
                                                                                
       
                                                         
       
                                                                    
                                                     
                                                                                                        
      
    Direction directionDetection(const QPoint& currentPosition) const;
    
    void beginDirectionDetection(const QPoint& startPosition);

private:
    
    
    struct {
        bool sliceScrollLoop;
        bool phaseScrollLoop;
        bool wraparound;
    } m_config;
    
    
    QPoint m_cursorIcon_lastPosition;
    
    int m_cursorIcon_lastIndex;
    
    static constexpr int CursorIconDontUpdate = -1;
    
    bool m_dragActive;
    
    
    struct 
    {
        bool wrappedToLeft; 
        bool wrappedToRight;
        bool wrappedToTop;
        bool wrappedToBottom;
        QPoint positionBeforeWrapping;
    } 
    m_wraparound;
    
    
    
    double m_stepLength;
    QPoint m_startPosition;
    double m_startLocation;
    bool m_scrollLoop;
    
    struct 
    {
        double stepLength;
        QPoint startPosition;
    } 
    m_directionDetection;
    
    Direction m_currentDirection;
    
    
    
    
    static constexpr unsigned int DefaultMinimumStepLength = 2;
    static constexpr unsigned int DefaultMaximumStepLength = 64;
    static constexpr unsigned int DefaultDirectionStepLength = 16;
    
    
    static constexpr unsigned int VerticalAxis = 0;
    static constexpr unsigned int HorizontalAxis = 1;
    
};

}

#endif 
