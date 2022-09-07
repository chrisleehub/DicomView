#ifndef DVIEWDYNAMICMATRIX_H
#define DVIEWDYNAMICMATRIX_H

#include <QList>

class QPoint;

namespace dview {

 
                                                                                                                        
                                                                                                                   
                                                                    

                                                                                                                           
                                                   

                                                                                                                                   
                              
   
class DynamicMatrix {
public:
    
    DynamicMatrix();
    
    void setValue(int row, int column, int value);
    
    int getValue(int row, int column) const;

    
    void print();

    
    QList<int> getLeftColumn() const;
    
    QList<int> getRightColumn() const;
    
    QList<int> getTopRow() const;
    
    QList<int> getBottomRow() const;

    
    bool isMaximizable() const;
    
    int getNumberOfRows() const;
    
    int getNumberOfColumns() const;

    
    int getRowBase() const;
    
    int getColumnBase() const;

    
    
    
    bool getPosition(int value, int &row, int &column) const;

private:
    
    QList<QList<int> > m_matrix;
    
    int m_indexRow;
    
    int m_indexColumn;
    
    int m_columnCount;
};

} 

#endif 
