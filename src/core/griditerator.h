#ifndef DVIEW_GRIDITERATOR_H
#define DVIEW_GRIDITERATOR_H

namespace dview {

 
                                                                                
  
                                                                                                                                     
  
class GridIterator
{
public:
    
    GridIterator(int rows, int columns);

    
    int rows() const;
    
    int columns() const;

    
    int row() const;
    
    int column() const;

    
    void next();

    
    bool isAtEnd() const;

private:
    
    int m_rows;
    
    int m_columns;
    
    int m_rowIndex;
    
    int m_columnIndex;

};

} 

#endif 
