#ifndef DVIEWCONTOURVOXELSHADER_H
#define DVIEWCONTOURVOXELSHADER_H

#include "voxelshader.h"

#include <vtkDirectionEncoder.h>

#include "trilinearinterpolator.h"

class vtkEncodedGradientEstimator;

namespace dview {

 
                                                                           
   
class ContourVoxelShader : public VoxelShader {

public:
    ContourVoxelShader();
    virtual ~ContourVoxelShader();

    
    void setGradientEstimator(vtkEncodedGradientEstimator *gradientEstimator);
    
    void setThreshold(double threshold);

    
    virtual HdrColor shade(const Vector3 &position, int offset, const Vector3 &direction, float remainingOpacity, const HdrColor &baseColor = HdrColor());
    
    virtual HdrColor shade(const Vector3 &position, const Vector3 &direction, const TrilinearInterpolator *interpolator, float remainingOpacity,
                            const HdrColor &baseColor = HdrColor());
    
    HdrColor nvShade(const Vector3 &position, int offset, const Vector3 &direction, float remainingOpacity, const HdrColor &baseColor = HdrColor());
    
    HdrColor nvShade(const Vector3 &position, const Vector3 &direction, const TrilinearInterpolator *interpolator, float remainingOpacity,
                      const HdrColor &baseColor = HdrColor());
    
    virtual QString toString() const;

protected:
    unsigned short *m_encodedNormals;
    vtkDirectionEncoder *m_directionEncoder;
    double m_threshold;

};

inline HdrColor ContourVoxelShader::shade(const Vector3 &position, int offset, const Vector3 &direction, float remainingOpacity, const HdrColor &baseColor)
{
    return nvShade(position, offset, direction, remainingOpacity, baseColor);
}

inline HdrColor ContourVoxelShader::shade(const Vector3 &position, const Vector3 &direction, const TrilinearInterpolator *interpolator, float remainingOpacity,
                                           const HdrColor &baseColor)
{
    return nvShade(position, direction, interpolator, remainingOpacity, baseColor);
}

inline HdrColor ContourVoxelShader::nvShade(const Vector3 &position, int offset, const Vector3 &direction, float remainingOpacity, const HdrColor &baseColor)
{
    Q_UNUSED(position);
    Q_UNUSED(remainingOpacity);

    Q_ASSERT(m_encodedNormals);
    Q_ASSERT(m_directionEncoder);

    if (baseColor.isTransparent() || baseColor.isBlack())
    {
        return baseColor;
    }

    float *gradient = m_directionEncoder->GetDecodedGradient(m_encodedNormals[offset]);
    Vector3 normal(gradient[0], gradient[1], gradient[2]);
    double dotProduct = direction * normal;
    if (dotProduct < 0.0)
    {
        dotProduct = -dotProduct;
    }
    HdrColor black(0.0, 0.0, 0.0, baseColor.alpha);

    return dotProduct < m_threshold ? black : baseColor;
}

inline HdrColor ContourVoxelShader::nvShade(const Vector3 &position, const Vector3 &direction, const TrilinearInterpolator *interpolator,
                                             float remainingOpacity, const HdrColor &baseColor)
{
    Q_UNUSED(remainingOpacity);

    Q_ASSERT(interpolator);
    Q_ASSERT(m_encodedNormals);
    Q_ASSERT(m_directionEncoder);

    if (baseColor.isTransparent() || baseColor.isBlack())
    {
        return baseColor;
    }

    int offsets[8];
    double weights[8];
    interpolator->getOffsetsAndWeights(position, offsets, weights);

    Vector3 normal;

    for (int i = 0; i < 8; i++)
    {
        float *gradient = m_directionEncoder->GetDecodedGradient(m_encodedNormals[offsets[i]]);
        Vector3 localNormal(gradient[0], gradient[1], gradient[2]);
        normal += weights[i] * localNormal;
    }

    double dotProduct = direction * normal;
    if (dotProduct < 0.0)
    {
        dotProduct = -dotProduct;
    }
    HdrColor black(0.0, 0.0, 0.0, baseColor.alpha);

    return dotProduct < m_threshold ? black : baseColor;
}

}

#endif
