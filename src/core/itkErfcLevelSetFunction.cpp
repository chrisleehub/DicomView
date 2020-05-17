                                                                         

                                                        
                                                                       
                
                                         
                             

                                                                 
                                                                            

                                                                    
                                                                        
                                                                    

                                                                          
#ifndef __itkErfcLevelSetFunction_txx_
#define __itkErfcLevelSetFunction_txx_

#include "itkErfcLevelSetFunction.h"
#include "itkImageRegionIterator.h"
#include "itkGradientAnisotropicDiffusionImageFilter.h"
#include "itkLaplacianImageFilter.h"
#include "itkImageFileWriter.h"

namespace itk {

template <class TImageType, class TFeatureImageType, class TMaskImageType>
void ErfcLevelSetFunction<TImageType, TFeatureImageType, TMaskImageType>
::CalculateSpeedImage()
{
  typename GradientAnisotropicDiffusionImageFilter<TFeatureImageType, TFeatureImageType>::Pointer
    diffusion  = GradientAnisotropicDiffusionImageFilter<TFeatureImageType, TFeatureImageType>::New();
  typename LaplacianImageFilter<TFeatureImageType, TFeatureImageType>::Pointer
    laplacian = LaplacianImageFilter<TFeatureImageType, TFeatureImageType>::New();

  ImageRegionIterator<FeatureImageType> lit;
  ImageRegionConstIterator<FeatureImageType>
    fit(this->GetFeatureImage(), this->GetFeatureImage()->GetRequestedRegion());
  ImageRegionConstIterator<MaskImageType>
    mit(this->GetMaskImage(), this->GetMaskImage()->GetRequestedRegion());
  ImageRegionIterator<ImageType>
    sit(this->GetSpeedImage(), this->GetFeatureImage()->GetRequestedRegion());

  if (m_EdgeWeight != 0.0)
    {
    diffusion->SetInput(this->GetFeatureImage());
    diffusion->SetConductanceParameter(m_SmoothingConductance);
    diffusion->SetTimeStep(m_SmoothingTimeStep);
    diffusion->SetNumberOfIterations(m_SmoothingIterations);

    laplacian->SetInput(diffusion->GetOutput());
    laplacian->Update();

    lit = ImageRegionIterator<FeatureImageType>(laplacian->GetOutput(),
                                          this->GetFeatureImage()->GetRequestedRegion());
    lit.GoToBegin();
    }

  
  this->GetSpeedImage()->CopyInformation(this->GetFeatureImage());

  
  ScalarValueType upper_threshold = static_cast<ScalarValueType>(m_UpperThreshold);
  ScalarValueType lower_threshold = static_cast<ScalarValueType>(m_LowerThreshold);
  ScalarValueType threshold=0;
  const float sqrt2 = 1.41421356;
  for ( fit.GoToBegin(), sit.GoToBegin(), mit.GoToBegin(); ! fit.IsAtEnd(); ++sit, ++fit, ++mit)
    {
    if (static_cast<ScalarValueType>(mit.Get()) == m_insideMaskValue)
      {
      sit.Set( static_cast<ScalarValueType>(m_multiplier));
      }
    else
      {
      if(fit.Get() < lower_threshold || fit.Get() > upper_threshold)
        {
        sit.Set(static_cast<ScalarValueType>(-1.0*m_multiplier));
        }
      else
        {
        
        threshold = (erfc(((double)fit.Get() - (m_mean - m_constant*m_variance) ) / (m_variance*sqrt2)) ) - 1.0;
        
        sit.Set(m_multiplier*threshold);
        }
      }
                             
       
                                                                                    
            
       
        
       
                                                         
        
    }
}

template <class TImageType, class TFeatureImageType, class TMaskImageType>
double ErfcLevelSetFunction<TImageType, TFeatureImageType, TMaskImageType>
::erfc(double x)
{
    
    
    
    
    
    const double a1 = -1.26551223,   a2 = 1.00002368,
    a3 =  0.37409196,   a4 = 0.09678418,
    a5 = -0.18628806,   a6 = 0.27886807,
    a7 = -1.13520398,   a8 = 1.48851587,
    a9 = -0.82215223,  a10 = 0.17087277;

    double v = 1.0; 
    double z = std::fabs(x);

    if (z <= 0) return v; 

    double t = 1.0/(1.0+0.5*z);

    v = t*std::exp((-z*z) +a1+t*(a2+t*(a3+t*(a4+t*(a5+t*(a6+t*(a7+t*(a8+t*(a9+t*a10)))))))));

    if (x < 0) v = 2.0-v; 

    return v;
 }



} 


#endif
