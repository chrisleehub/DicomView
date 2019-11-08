#ifndef DVIEWPERPENDICULARDISTANCETOOL_H
#define DVIEWPERPENDICULARDISTANCETOOL_H

#include "genericdistancetool.h"

namespace dview {

 
                               

                                  
                                  
                                                                                                                
                                                                                         
                                                                                           

                                                                                                    
                                                                                                                                     
                                                                                                                                                 
                                                                                                                                                               
               
                                                                                                                        

                                                                                                                             

                                                                                            

                                                                                                                                   
                                                                                                                                   

                                                                                           
                                                                                    

                                     
   
class PerpendicularDistanceTool : public GenericDistanceTool {

Q_OBJECT

public:

    explicit PerpendicularDistanceTool(QViewer *viewer, QObject *parent = nullptr);
    ~PerpendicularDistanceTool() override;

protected:
    void handleLeftButtonPress() override;
    void handleMouseMove() override;
    void abortDrawing() override;

private:

    
    enum State { NotDrawing, DrawingReferenceLine, DrawingFirstPerpendicularLine, DrawingSecondPerpendicularLine };

private:

    
    void handleClick();
    
    void addFirstPoint();
    
    void addSecondPoint();
    
    void addThirdPoint();
    
    void addFourthPoint();
    
    void updateReferenceLine();
    
    
    void updateFirstPerpendicularLine();
    
    
    void updateSecondPerpendicularLine();
    
    void updateReferenceLineAndRender();
    
    void updateFirstPerpendicularLineAndRender();
    
    void updateSecondPerpendicularLineAndRender();
    
    void drawDistance();
    
    void drawDistanceLine();

    
    void equalizeDepth();

private slots:

    
    void reset();

private:

    
    QPointer<DrawerLine> m_referenceLine;
    
    QPointer<DrawerLine> m_firstPerpendicularLine;
    
    QPointer<DrawerLine> m_secondPerpendicularLine;

    
    State m_state;

};

}

#endif
