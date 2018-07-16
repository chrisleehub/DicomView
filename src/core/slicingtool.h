#ifndef DVIEWSLICINGTOOL_H
#define DVIEWSLICINGTOOL_H

#include "tool.h"


#include <QVector>

namespace dview {

class Q2DViewer;

 
                                                                                      

                                                                                                                                      

                                              
                          
                                                     
                                             

                                                                                                             

                                                                                                                          
                                         
                                   
                                          
                                   
                                          
                                   
                                           
                                   

                                                                                                      
                                         
                                         
                                           
                                          
                                                     
                                                        

                                                                                                     
                                        
                                        
                                          
                                         
                                                    
                                                       

                                                                                                                                                              
                                                                                                                                                           
                             

                                                                                                                                                         
                                                
                                                  

                                                                                                                                                             
                                                                                                                                                               
                                                                                            

                                                                                                                                                        
  
class SlicingTool : public Tool {
    Q_OBJECT
public:
    
    enum class SlicingMode { 
        None,                                           
        Slice,                                                              
        Phase,                                                              
        Volume                                                               
    };

    
    explicit SlicingTool(QViewer *viewer, QObject *parent = nullptr);
    ~SlicingTool() override;
    
    
    
    
                                                     
                                                                                  
      
    
    double getMinimum(SlicingMode mode) const;
                                                     
                                                                                   
      
    
    double getMaximum(SlicingMode mode) const;
                                                                              
                                              
      
    double getRangeSize(SlicingMode mode) const;
    
                                                     
       
                                                                         
       
                                                                                  
      
    double getLocation(SlicingMode mode) const;
    
                                                            
       
                                                                                                
                                                                                    
                                                                                               
                                                                                                  
       
                                                                       
       
                                                   
                                                   
      
    double setLocation(SlicingMode mode, double location);
    
                                                  
       
                                                                                                 
       
            
                                                                         
               
       
                                                             
                                                         
                                                       
                                                             
                                                                
       
                                                         
                                                                             
                                                        
      
    double incrementLocation(SlicingMode mode, double shift);
    
    
    
    unsigned int getNumberOfAxes() const;
                                                 
       
                                                                                                                      
      
    void setNumberOfAxes(unsigned int numberOfAxes);
    
                                              
                                                                                            
      
    SlicingMode getMode(unsigned int axis) const;
                                         
       
                                                         
      
    void setMode(unsigned int axis, SlicingMode mode);
    
    
    
                                                                                
       
                                                                                                 
      
    double getMinimum(unsigned int axis) const;
                                                                                
       
                                                                                                 
      
    double getMaximum(unsigned int axis) const;
                                                                                  
       
                                                                                                 
      
    double getRangeSize(unsigned int axis) const;
                                                                                 
       
                                                                                                 
      
    double getLocation(unsigned int axis) const;
                                                                                            
       
                                                                                                 
      
    double setLocation(unsigned int axis, double location);
                                                                                               
       
                                                                                                 
      
    double incrementLocation(unsigned int axis, double shift);
    
    
public slots:
    
    virtual void reassignAxes() = 0;
    
protected:
    
    bool m_volumeInitialPositionToMaximum;
    Q2DViewer* m_2DViewer;

private:
    QVector<SlicingMode> m_axes;
};

}

#endif 
