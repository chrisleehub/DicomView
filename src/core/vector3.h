#ifndef VECTOR3_H
#define VECTOR3_H

#include <array>
#include <cmath>

#include <QDataStream>
#include <QString>
#include <QVector3D>

namespace dview {

 
                         

                                                                              
   
template <class T>
class TVector3 {

public:
    
    static T dot(const TVector3<T> &v1, const TVector3<T> &v2);
    
    static TVector3<T> cross(const TVector3<T> &v1, const TVector3<T> &v2);

    TVector3();
    TVector3(T x, T y, T z);
    TVector3(const QVector3D &v);
    template <class C>
    TVector3(C v[3]);
    template <class C>
    TVector3(const std::array<C, 3> &v);
    template <class C>
    TVector3(const TVector3<C> &v);

    template <class C>
    operator std::array<C, 3>() const;
    std::array<T, 3> toArray() const;

    
    void set(T x, T y, T z);

    
    T length() const;
    
    T lengthSquared() const;
    
    TVector3<T>& normalize();

    
    template <class C>
    TVector3<T>& operator =(const TVector3<C> &v);

    
    bool operator ==(const TVector3<T> &v) const;
    
    bool operator !=(const TVector3<T> &v) const;

    
    TVector3<T> operator +() const;
    
    TVector3<T> operator -() const;
    
    TVector3<T> operator +(const TVector3<T> &v) const;
    
    TVector3<T>& operator +=(const TVector3<T> &v);
    
    TVector3<T> operator -(const TVector3<T> &v) const;
    
    TVector3<T>& operator -=(const TVector3<T> &v);
    

    
    T operator *(const TVector3<T> &v) const;
    

    
    TVector3<T> operator ^(const TVector3<T> &v) const;

    
    QString toString() const;
    operator QString() const;

    
    template <class C>
    friend TVector3<C> operator *(double a, const TVector3<C> &v);
    
    template <class C>
    friend TVector3<C> operator *(const TVector3<C> &v, double a);
    
    template <class C>
    friend TVector3<C>& operator *=(TVector3<C> &v, double a);
    
    template <class C>
    friend TVector3<C> operator /(const TVector3<C> &v, double a);
    
    template <class C>
    friend TVector3<C>& operator /=(TVector3<C> &v, double a);

    
    template <class C>
    friend QDataStream& operator >>(QDataStream &in, TVector3<C> &v);
    
    template <class C>
    friend QDataStream& operator <<(QDataStream &out, const TVector3<C> &v);

public:
    
    T x, y, z;

};

template <class T>
inline T TVector3<T>::dot(const TVector3<T> &v1, const TVector3<T> &v2)
{
    return v1 * v2;
}

template <class T>
inline TVector3<T> TVector3<T>::cross(const TVector3<T> &v1, const TVector3<T> &v2)
{
    return v1 ^ v2;
}

template <class T>
inline TVector3<T>::TVector3()
 : x(0.0), y(0.0), z(0.0)
{
}

template <class T>
inline TVector3<T>::TVector3(T aX, T aY, T aZ)
 : x(aX), y(aY), z(aZ)
{
}

template <class T>
inline TVector3<T>::TVector3(const QVector3D &v)
 : x(v.x()), y(v.y()), z(v.z())
{
}

template <class T>
template <class C>
inline TVector3<T>::TVector3(C v[3])
 : x(v[0]), y(v[1]), z(v[2])
{
}

template <class T>
template <class C>
inline TVector3<T>::TVector3(const std::array<C, 3> &v)
 : x(v[0]), y(v[1]), z(v[2])
{
}

template <class T>
template <class C>
inline TVector3<T>::TVector3(const TVector3<C> &v)
 : x(v.x), y(v.y), z(v.z)
{
}

template <class T>
template <class C>
inline TVector3<T>::operator std::array<C, 3>() const
{
    return std::array<C, 3>{{x, y, z}};
}

template <class T>
inline std::array<T, 3> TVector3<T>::toArray() const
{
    return std::array<T, 3>(*this);
}

template <class T>
inline void TVector3<T>::set(T x, T y, T z)
{
    this->x = x; this->y = y; this->z = z;
}

template <class T>
inline T TVector3<T>::length() const
{
    return sqrt(x * x + y * y + z * z);
}

template <class T>
inline T TVector3<T>::lengthSquared() const
{
    return x * x + y * y + z * z;
}

template <class T>
inline TVector3<T>& TVector3<T>::normalize()
{
    T length = this->length();
    x /= length; y /= length; z /= length;
    return *this;
}

template <class T>
template <class C>
inline TVector3<T>& TVector3<T>::operator =(const TVector3<C> &v)
{
    x = v.x; y = v.y; z = v.z;
    return *this;
}

template <class T>
inline bool TVector3<T>::operator ==(const TVector3<T> &v) const
{
    return x == v.x && y == v.y && z == v.z;
}

template <class T>
inline bool TVector3<T>::operator !=(const TVector3<T> &v) const
{
    return x != v.x || y != v.y || z != v.z;
}

template <class T>
inline TVector3<T> TVector3<T>::operator +() const
{
    return *this;
}

template <class T>
inline TVector3<T> TVector3<T>::operator -() const
{
    return TVector3<T>(-x, -y, -z);
}

template <class T>
inline TVector3<T> TVector3<T>::operator +(const TVector3<T> &v) const
{
    return TVector3<T>(x + v.x, y + v.y, z + v.z);
}

template <class T>
inline TVector3<T>& TVector3<T>::operator +=(const TVector3<T> &v)
{
    x += v.x; y += v.y; z += v.z;
    return *this;
}

template <class T>
inline TVector3<T> TVector3<T>::operator -(const TVector3<T> &v) const
{
    return TVector3<T>(x - v.x, y - v.y, z - v.z);
}

template <class T>
inline TVector3<T>& TVector3<T>::operator -=(const TVector3<T> &v)
{
    x -= v.x; y -= v.y; z -= v.z;
    return *this;
}


template <class T>
inline T TVector3<T>::operator *(const TVector3<T> &v) const
{
    return x * v.x + y * v.y + z * v.z;
}


template <class T>
inline TVector3<T> TVector3<T>::operator ^(const TVector3<T> &v) const
{
    return TVector3<T>(y * v.z - z * v.y, z * v.x - x * v.z, x * v.y - y * v.x);
}

template <class T>
inline QString TVector3<T>::toString() const
{
    return QString("(%1, %2, %3)").arg(x).arg(y).arg(z);
}

template <class T>
inline TVector3<T>::operator QString() const
{
    return toString();
}

template <class T>
inline TVector3<T> operator *(double a, const TVector3<T> &v)
{
    return TVector3<T>(a * v.x, a * v.y, a * v.z);
}

template <class T>
inline TVector3<T> operator *(const TVector3<T> &v, double a)
{
    return TVector3<T>(v.x * a, v.y * a, v.z * a);
}

template <class T>
inline TVector3<T>& operator *=(TVector3<T> &v, double a)
{
    v.x *= a; v.y *= a; v.z *= a;
    return v;
}

template <class T>
inline TVector3<T> operator /(const TVector3<T> &v, double a)
{
    return TVector3<T>(v.x / a, v.y / a, v.z / a);
}

template <class T>
inline TVector3<T>& operator /=(TVector3<T> &v, double a)
{
    v.x /= a; v.y /= a; v.z /= a;
    return v;
}

template <class T>
inline QDataStream& operator >>(QDataStream &in, TVector3<T> &v)
{
    in >> v.x >> v.y >> v.z;
    return in;
}

template <class T>
inline QDataStream& operator <<(QDataStream &out, const TVector3<T> &v)
{
    out << v.x << v.y << v.z;
    return out;
}

typedef TVector3<float> Vector3Float;
typedef TVector3<double> Vector3Double;
typedef TVector3<double> Vector3;

}

#endif
