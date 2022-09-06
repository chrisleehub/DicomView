#ifndef TRANSFERFUNCTIONTEMPLATE_H
#define TRANSFERFUNCTIONTEMPLATE_H

#include "logging.h"
#include "mathtools.h"

#include <QMap>
#include <QString>

namespace dview {


template <typename T>
class TransferFunctionTemplate;


template <typename T>
QDataStream& operator <<(QDataStream &stream, const TransferFunctionTemplate<T> &transferFunction);
template <typename T>
QDataStream& operator >>(QDataStream &stream, TransferFunctionTemplate<T> &transferFunction);

 
                                                                                                                                             
                                        
                                                                                                                                             
                                               

                                                                                                                                          
                               
   
template <typename T>
class TransferFunctionTemplate {

public:
    
    
    bool operator ==(const TransferFunctionTemplate<T> &transferFunction) const;

    
    const QString& name() const;
    
    void setName(const QString &name);

    
    T operator ()(double x) const;
    
    T get(double x) const;
    
    void set(double x, const T &y);
    
    void unset(double x);
    
    void clear();
    
    bool isSet(double x) const;

    
    bool isEmpty() const;

    
    QList<double> keys() const;

    
    void trim(double x1, double x2);
    
    void simplify();

    
    friend QDataStream& operator << <>(QDataStream &stream, const TransferFunctionTemplate &transferFunction);
    
    friend QDataStream& operator >> <>(QDataStream &stream, TransferFunctionTemplate &transferFunction);

protected:
    
    TransferFunctionTemplate();

protected:
    
    QString m_name;
    
    QMap<double, T> m_map;

private:

    
    static T defaultValue();
    
    static T linearInterpolation(const T &a, const T &b, double alpha);

};

template <typename T>
bool TransferFunctionTemplate<T>::operator ==(const TransferFunctionTemplate<T> &transferFunction) const
{
    return m_name == transferFunction.m_name && m_map == transferFunction.m_map;
}

template <typename T>
const QString& TransferFunctionTemplate<T>::name() const
{
    return m_name;
}

template <typename T>
void TransferFunctionTemplate<T>::setName(const QString &name)
{
    m_name = name;
}

template <typename T>
T TransferFunctionTemplate<T>::operator ()(double x) const
{
    return get(x);
}

template <typename T>
T TransferFunctionTemplate<T>::get(double x) const
{
    Q_ASSERT(!MathTools::isNaN(x));

    if (m_map.isEmpty())
    {
        DEBUG_LOG("La funció de transferència és buida. Retornem un valor per defecte.");
        WARN_LOG("La funció de transferència és buida. Retornem un valor per defecte.");
        return defaultValue();
    }

    typename QMap<double, T>::const_iterator lowerBound = m_map.lowerBound(x);

    
    if (lowerBound == m_map.end())
    {
        return (--lowerBound).value();
    }

    
    if (lowerBound.key() == x || lowerBound == m_map.begin())
    {
        return lowerBound.value();
    }

    typename QMap<double, T>::const_iterator a = lowerBound - 1, b = lowerBound;
    double alpha = (x - a.key()) / (b.key() - a.key());

    return linearInterpolation(a.value(), b.value(), alpha);
}

template <typename T>
void TransferFunctionTemplate<T>::set(double x, const T &y)
{
    
    
    m_map[x] = y;
}

template <typename T>
void TransferFunctionTemplate<T>::unset(double x)
{
    Q_ASSERT(!MathTools::isNaN(x));
    m_map.remove(x);
}

template <typename T>
void TransferFunctionTemplate<T>::clear()
{
    m_map.clear();
}

template <typename T>
bool TransferFunctionTemplate<T>::isSet(double x) const
{
    return m_map.contains(x);
}

template <typename T>
bool TransferFunctionTemplate<T>::isEmpty() const
{
    return m_map.isEmpty();
}

template <typename T>
QList<double> TransferFunctionTemplate<T>::keys() const
{
    return m_map.keys();
}

template <typename T>
void TransferFunctionTemplate<T>::trim(double x1, double x2)
{
    Q_ASSERT(!MathTools::isNaN(x1));
    Q_ASSERT(!MathTools::isNaN(x2));
    Q_ASSERT(x1 <= x2);

    if (m_map.isEmpty())
    {
        DEBUG_LOG("La funció de transferència és buida.");
        WARN_LOG("La funció de transferència és buida.");
        return;
    }

    
    set(x1, get(x1));
    set(x2, get(x2));

    
    QMutableMapIterator<double, T> it(m_map);
    while (it.hasNext())
    {
        it.next();
        if (it.key() < x1)
        {
            it.remove();
        }
        else
        {
            break;
        }
    }
    it.toBack();
    while (it.hasPrevious())
    {
        it.previous();
        if (it.key() > x2)
        {
            it.remove();
        }
        else
        {
            break;
        }
    }
}

template <typename T>
void TransferFunctionTemplate<T>::simplify()
{
    QList<double> keys = m_map.keys();

    foreach (double x, keys)
    {
        if (m_map.size() == 1)
        {
            
            break;
        }
        T y = get(x);
        unset(x);
        if (get(x) != y)
        {
            set(x, y);
        }
    }
}

template <typename T>
QDataStream& operator <<(QDataStream &stream, const TransferFunctionTemplate<T> &transferFunction)
{
    return stream << transferFunction.m_name << transferFunction.m_map;
}

template <typename T>
QDataStream& operator >>(QDataStream &stream, TransferFunctionTemplate<T> &transferFunction)
{
    return stream >> transferFunction.m_name >> transferFunction.m_map;
}

template <typename T>
TransferFunctionTemplate<T>::TransferFunctionTemplate()
{
}

template <typename T>
T TransferFunctionTemplate<T>::defaultValue()
{
    return T();
}

template <typename T>
T TransferFunctionTemplate<T>::linearInterpolation(const T &a, const T &b, double alpha)
{
    Q_ASSERT(!MathTools::isNaN(alpha));
    return a + alpha * (b - a);
}

} 

#endif 
