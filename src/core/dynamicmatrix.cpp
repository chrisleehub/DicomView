#include "dynamicmatrix.h"
#include "logging.h"

#include <QList>
#include <QPoint>
#include <QString>

namespace dview {

DynamicMatrix::DynamicMatrix()
{
    m_indexRow = 0;
    m_indexColumn = 0;
    m_columnCount = 0;
}

void DynamicMatrix::setValue(int row, int column, int value)
{
    
    
    int listSelected = row + m_indexRow;
    
    if (listSelected < 0)
    {
        
        for (int i = m_indexRow; i < -1 * row; i++)
        {
            QList<int> list;
            for (int j = 0; j < m_columnCount; j++)
            {
                list.append(-1);
            }
            m_matrix.insert(m_matrix.begin(), list);
            m_indexRow++;
        }
        listSelected = row + m_indexRow;
    }
    
    else if (listSelected >= m_matrix.count())
    {
        for (int i = m_matrix.count() - 1; i < listSelected; i++)
        {
            QList<int> list;
            for (int j = 0; j < m_columnCount; j++)
            {
                list.append(-1);
            }
            m_matrix.append(list);
        }
    }
    
    
    int columnSelected = column + m_indexColumn;
    if (columnSelected < 0)
    {
        for (int i = m_indexColumn; i < -1 * column; i++)
        {
            for (int j = 0; j < m_matrix.count(); j++)
            {
                m_matrix[j].insert(m_matrix[j].begin(), -1);
            }
            m_indexColumn++;
            m_columnCount++;
        }
        columnSelected = column + m_indexColumn;
    }
    
    else if (columnSelected >= m_columnCount)
    {
        for (int i = m_columnCount - 1; i < columnSelected; i++)
        {
            for (int j = 0; j < m_matrix.count(); j++)
            {
                m_matrix[j].append(-1);
            }
            m_columnCount++;
        }
    }

    
    m_matrix[listSelected][columnSelected] = value;
}

int DynamicMatrix::getValue(int row, int column) const
{
    
    int rowSelected = m_indexRow + row;
    int columnSelected = m_indexColumn + column;
    
    if (rowSelected < 0 || rowSelected > m_matrix.count() || columnSelected < 0 || columnSelected > m_columnCount)
    {
        
        return -1;
    }
    else
    {
        return m_matrix[rowSelected][columnSelected];
    }
}

QList<int> DynamicMatrix::getLeftColumn() const
{
    
    QList<int> result;
    for (int i = m_matrix.count() - 1; i >= 0; i--)
    {
        result.append(m_matrix[i][0]);
    }
    return result;
}

QList<int> DynamicMatrix::getRightColumn() const
{
    
    QList<int> result;
    for (int i = m_matrix.count() - 1; i >= 0; i--)
    {
        result.append(m_matrix[i][m_columnCount - 1]);
    }
    return result;
}

QList<int> DynamicMatrix::getTopRow() const
{
    
    return m_matrix[m_matrix.count() - 1];
}

QList<int> DynamicMatrix::getBottomRow() const
{
    
    return m_matrix[0];
}

void DynamicMatrix::print()
{
    
    
    
    
    
    
    QString result("");
    for (int j = 0; j < m_columnCount; j++)
    {
        result = result + QString("##");
    }
    DEBUG_LOG(result);
    
    for (int i = m_matrix.count() - 1; i >= 0; i--)
    {
        result = QString("");
        for (int j = 0; j < m_columnCount; j++)
        {
            if (m_matrix[i][j] != -1)
            {
                result = result + QString(" ") + QString::number(m_matrix[i][j]);
            }
            else
            {
                result = result + QString("  ");
            }
        }
        DEBUG_LOG(result);
    }
    
    result = QString("");
    for (int j = 0; j < m_columnCount; j++)
    {
        result = result + QString("##");
    }
    DEBUG_LOG(result);
}

bool DynamicMatrix::isMaximizable() const
{
    
    return m_columnCount > 1 || m_matrix.count() > 1;
}

int DynamicMatrix::getNumberOfRows() const
{
    return m_matrix.count();
}

int DynamicMatrix::getNumberOfColumns() const
{
    return m_columnCount;
}

int DynamicMatrix::getRowBase() const
{
    return -m_indexRow;
}

int DynamicMatrix::getColumnBase() const
{
    return -m_indexColumn;
}

bool DynamicMatrix::getPosition(int value, int &row, int &column) const
{
    for (int r = 0; r < m_matrix.count(); r++)
    {
        int c = m_matrix[r].indexOf(value);

        if (c != -1)
        {
            row = r - m_indexRow;
            column = c - m_indexColumn;
            return true;
        }
    }

    return false;
}

} 
