#ifndef DVIEWMATHTOOLS_H
#define DVIEWMATHTOOLS_H

#include "vector3.h"

#include <limits>

#include <QList>
#include <QVector>

class QVector2D;
class QVector3D;

namespace dview {

 
                                                                             
                                                                                   
                                
   
class MathTools {
public:
    enum IntersectionResults { ParallelLines, SkewIntersection, LinesIntersect };

 
                          
                                                                      
  
static constexpr double PiNumber = 3.14159265358979323846;                                  
static constexpr long double PiNumberDivBy2Long = 1.5707963267948966192313216916397514L;    
static constexpr double RadiansToDegreesAsDouble = 57.29577951308232;

static constexpr double Epsilon = 1e-9;

static constexpr double DoubleMaximumValue = std::numeric_limits<double>::max();








template<typename T>
static T getBoundedValue(T value, T minimum, T maximum, bool loop)
{
    T boundedValue = value;
    
    if (loop)
    {
        if (boundedValue < minimum)
        {
            boundedValue = maximum;
        }
        else if (value > maximum)
        {
            boundedValue = minimum;
        }
    }
    else
    {
        boundedValue = qBound(minimum, value, maximum);
    }

    return boundedValue;
}



template<typename T>
static bool isInsideRange(T value, T min, T max)
{
    return value >= min && value <= max;
}


static bool isOdd(int x);
static bool isEven(int x);


static int roundToNearestInteger(double x);


static constexpr float degreesToRadians(float degrees);
static constexpr float radiansToDegrees(float radians);


static double logTwo(double x);



static bool closeEnough(float f1, float f2);



template <class T>
static bool almostEqual(T x, T y, T absoluteEpsilon = std::numeric_limits<T>::epsilon(), T relativeEpsilon = Epsilon)
{
    
    T difference = std::abs(x - y);

    if (difference <= absoluteEpsilon)
    {
        return true;
    }
    else
    {
        return difference <= std::max(std::abs(x), std::abs(y)) * relativeEpsilon;
    }
}


static bool almostEqual(const Vector3 &v1, const Vector3 &v2, double absoluteEpsilon = std::numeric_limits<double>::epsilon(),
                        double relativeEpsilon = Epsilon);


static double getDistance3D(const Vector3 &firstPoint, const Vector3 &secondPoint);




static double randomDouble(double minimum, double maximum);
static int randomInt(int minimum, int maximum);




static double getPointToClosestEdgeDistance(double point3D[3], const QList<QVector<double> > &pointsList, bool lastToFirstEdge, double closestPoint[3], int &closestEdge);



static double getPointToFiniteLineDistance(double point[3], double lineFirstPoint[3], double lineSecondPoint[3], double closestPoint[3]);







static int planeIntersection(double p[3], double n[3], double q[3], double m[3], double r[3], double t[3]);








static double* infiniteLinesIntersection(double *p1, double *p2, double *p3, double *p4, int &state);






static QVector3D directorVector(const QVector3D &point1, const QVector3D &point2);


static double modulus(double vector[3]);


static double dotProduct(double vector1[3], double vector2[3]);


static void crossProduct(double vectorDirector1[3], double vectorDirector2[3], double crossProductVector[3]);


static double normalize(double vector[3]);


static double angleInRadians(const QVector2D &vector);

static double angleInDegrees(const QVector2D &vector);


static double angleInRadians(const Vector3 &vec1, const Vector3 &vec2);
static double angleInDegrees(const Vector3 &vec1, const Vector3 &vec2);


static bool isNaN(double x);


static unsigned int roundUpToPowerOf2(unsigned int v);


static unsigned int roundUpToMultipleOfNumber(unsigned int i, unsigned int multiple);

private:
    
    static void initializeRandomSeed();
};

inline bool MathTools::isOdd(int x)
{
    return (x % 2);
}

inline bool MathTools::isEven(int x)
{
    return !isOdd(x);
}

inline int MathTools::roundToNearestInteger(double x)
{
    return static_cast<int>(std::lround(x));
}

inline constexpr float MathTools::degreesToRadians(float degrees)
{
    return static_cast<float>((static_cast<double>(degrees) * PiNumber) / 180.0);
}

inline constexpr float MathTools::radiansToDegrees(float radians)
{
    return static_cast<float>((static_cast<double>(radians) * 180.0) / PiNumber);
}

inline bool MathTools::almostEqual(const Vector3 &v1, const Vector3 &v2, double absoluteEpsilon, double relativeEpsilon)
{
    return almostEqual(v1.x, v2.x, absoluteEpsilon, relativeEpsilon) &&
            almostEqual(v1.y, v2.y, absoluteEpsilon, relativeEpsilon) &&
            almostEqual(v1.z, v2.z, absoluteEpsilon, relativeEpsilon);
}

} 

#endif
