                                                                         

                                                        
                                                    
                
                                         
                              

                                                                 
                                                                            

                                                                    
                                                                        
                                                                    

                                                                          
#ifndef __itkErfcLevelSetFunction_h_
#define __itkErfcLevelSetFunction_h_

#include "itkSegmentationLevelSetFunction.h"
#include "itkNumericTraits.h"
namespace itk {

                             
  
                                                             
                                                          
  
                                                                                    
                                                                                  
                                                                              
                                                                          
                                                                              
                                                         
  
                                                                      
                                                                       
                                                                          
                                                                             
                                                                            
                
  
        
                                                                       
                                                                               
  
       
                                                                                                                                          
  
                                        
                                 
template <class TImageType, class TFeatureImageType = TImageType, class TMaskImageType = TImageType>
class ITK_EXPORT ErfcLevelSetFunction
  : public SegmentationLevelSetFunction<TImageType, TFeatureImageType>
{
public:
                              
  typedef ErfcLevelSetFunction Self;
  typedef SegmentationLevelSetFunction<TImageType, TFeatureImageType> Superclass;
  typedef SmartPointer<Self> Pointer;
  typedef SmartPointer<const Self> ConstPointer;
  typedef TFeatureImageType FeatureImageType;
  typedef TMaskImageType MaskImageType;
  typedef typename MaskImageType::PixelType MaskPixelType;

                                                     
  itkNewMacro(Self);

                                                     
  itkTypeMacro( ErfcLevelSetFunction, SegmentationLevelSetFunction );

                                                  
  typedef typename Superclass::ImageType ImageType;
  typedef typename Superclass::ScalarValueType ScalarValueType;
  typedef typename Superclass::FeatureScalarType FeatureScalarType;
  typedef typename Superclass::RadiusType RadiusType;

                                                  
  itkStaticConstMacro(ImageDimension, unsigned int,
                      Superclass::ImageDimension);

                              
  void SetUpperThreshold(FeatureScalarType f)
  { m_UpperThreshold = f; }
  FeatureScalarType GetUpperThreshold() const
  { return m_UpperThreshold; }
  void SetLowerThreshold(FeatureScalarType f)
  { m_LowerThreshold = f; }
  FeatureScalarType GetLowerThreshold() const
  { return m_LowerThreshold; }

  virtual void CalculateSpeedImage();

  virtual void Initialize(const RadiusType &r)
  {
    Superclass::Initialize(r);

    this->SetAdvectionWeight( NumericTraits<ScalarValueType>::Zero);
    this->SetPropagationWeight(-1.0 * NumericTraits<ScalarValueType>::One);
    this->SetCurvatureWeight(NumericTraits<ScalarValueType>::One);
  }

                                                                             
                                                    
  void SetEdgeWeight(const ScalarValueType p)
  {
    m_EdgeWeight = p;
  }
  ScalarValueType GetEdgeWeight() const
  {
    return m_EdgeWeight;
  }

                                                                           
                                                                   
                   
  void SetSmoothingConductance(const ScalarValueType p)
  {
    m_SmoothingConductance = p;
  }
  ScalarValueType GetSmoothingConductance() const
  {
    return m_SmoothingConductance;
  }

                                                                           
                                                                             
                  
  void SetSmoothingIterations(const int p)
  {
    m_SmoothingIterations = p;
  }
  int GetSmoothingIterations() const
  {
    return m_SmoothingIterations;
  }

                                                                           
                                                                        
            
  void SetSmoothingTimeStep(const ScalarValueType i)
  {
    m_SmoothingTimeStep = i;
  }
  ScalarValueType GetSmoothingTimeStep() const
  {
    return m_SmoothingTimeStep;
  }

  void SetMaskImage(const typename MaskImageType::Pointer im)
  {
    m_maskImage = im;
  }
  typename MaskImageType::Pointer GetMaskImage()
  {
    return m_maskImage;
  }

  void SetMean(const float i)  {    m_mean = i;  }
  float GetMean() const  {    return m_mean;  }

  void SetVariance(const float i)  {    m_variance = i;  }
  float GetVariance() const  {    return m_variance;  }

  void SetConstant(const float i)  {    m_constant = i;  }
  float GetConstant() const  {    return m_constant;  }

  void SetMultiplier(const float i)  {    m_multiplier = i;  }
  float GetMultiplier() const  {    return m_multiplier;  }

  void SetAlpha(const float i)  {    m_alpha = i;  }
  float GetAlpha() const  {    return m_alpha;  }

  void SetMaskInsideValue(const MaskPixelType i)  {  m_insideMaskValue = i;  }
  MaskPixelType GetMaskInsideValue() const  {    return m_insideMaskValue;  }

protected:
  ErfcLevelSetFunction()
  {
    m_UpperThreshold = NumericTraits<FeatureScalarType>::max();
    m_LowerThreshold = NumericTraits<FeatureScalarType>::NonpositiveMin();
    this->SetAdvectionWeight(0.0);
    this->SetPropagationWeight(1.0);
    this->SetCurvatureWeight(1.0);
    this->SetSmoothingIterations(5);
    this->SetSmoothingConductance(0.8);
    this->SetSmoothingTimeStep(0.1);
    this->SetEdgeWeight(0.0);
    this->SetMean(30.0);
    this->SetVariance(20.0);
    this->SetConstant(1.0);
    this->SetMultiplier(1.0);
    this->SetAlpha(1.0);
    this->SetMaskInsideValue(255);
  }
  virtual ~ErfcLevelSetFunction(){}

  ErfcLevelSetFunction(const Self&); 
  void operator=(const Self&); 

  void PrintSelf(std::ostream& os, Indent indent) const
  {
    
    os << indent << "UpperThreshold: " << m_UpperThreshold << std::endl;
    os << indent << "LowerThreshold: " << m_LowerThreshold << std::endl;
    os << indent << "EdgeWeight: " << m_EdgeWeight << std::endl;
    os << indent << "SmoothingTimeStep: " << m_SmoothingTimeStep << std::endl;
    os << indent << "SmoothingIterations: " << m_SmoothingIterations << std::endl;
    os << indent << "SmoothingConductance: " << m_SmoothingConductance << std::endl;
    os << indent << "Mean: " << m_mean << std::endl;
    os << indent << "Variance: " << m_variance << std::endl;
    os << indent << "Constant: " << m_constant << std::endl;
    os << indent << "Multiplier: " << m_multiplier << std::endl;
    os << indent << "Alpha: " << m_alpha << std::endl;
    os << indent << "InsideMaskValue: " << m_insideMaskValue << std::endl;
  }

  double erfc(double x);

  FeatureScalarType m_UpperThreshold;
  FeatureScalarType m_LowerThreshold;
  ScalarValueType   m_EdgeWeight;
  ScalarValueType   m_SmoothingConductance;
  int               m_SmoothingIterations;
  ScalarValueType   m_SmoothingTimeStep;
  typename MaskImageType::Pointer m_maskImage;
  float m_mean;
  float m_constant;
  float m_variance;
  float m_multiplier;
  float m_alpha;
  MaskPixelType m_insideMaskValue;
};

} 

#ifndef ITK_MANUAL_INSTANTIATION
#include "itkErfcLevelSetFunction.cpp"
#endif

#endif
