#include "imagepipeline.h"

#include "phasefilter.h"
#include "voilut.h"
#include "vtkRunThroughFilter.h"
#include "windowlevelfilter.h"

#include <vtkImageData.h>

namespace dview {

ImagePipeline::ImagePipeline()
 : m_input(nullptr), m_enableColorMapping(false), m_hasTransferFunction(false)
{
    m_phaseFilter = new PhaseFilter();
    m_windowLevelLUTFilter = new WindowLevelFilter();
    m_outputFilter = vtkRunThroughFilter::New();
}

ImagePipeline::~ImagePipeline()
{
    delete m_phaseFilter;
    delete m_windowLevelLUTFilter;
    m_outputFilter->Delete();
}

void ImagePipeline::setInput(vtkImageData *input)
{
    m_input = input;
    rebuild();
}

void ImagePipeline::setInput(FilterOutput input)
{
    setInput(input.getVtkImageData());
}

void ImagePipeline::setNumberOfPhases(int numberOfPhases)
{
    m_phaseFilter->setNumberOfPhases(numberOfPhases);
    rebuild();
}

void ImagePipeline::setPhase(int phase)
{
    m_phaseFilter->setPhase(phase);
}

vtkImageData* ImagePipeline::getPhaseOutput()
{
    return m_phaseFilter->getOutput().getVtkImageData();
}

void ImagePipeline::enableColorMapping(bool enable)
{
    m_enableColorMapping = enable;
    rebuild();
}

void ImagePipeline::setVoiLut(const VoiLut &voiLut)
{
    m_windowLevelLUTFilter->setWindowLevel(voiLut.getWindowLevel());

    if (!m_hasTransferFunction)
    {
        if (voiLut.isLut())
        {
            m_windowLevelLUTFilter->setTransferFunction(voiLut.getLut());
        }
        else
        {
            m_windowLevelLUTFilter->clearTransferFunction();
        }
    }
}

void ImagePipeline::setTransferFunction(const TransferFunction &transferFunction)
{
    m_windowLevelLUTFilter->setTransferFunction(transferFunction);
    m_hasTransferFunction = true;
}

void ImagePipeline::clearTransferFunction()
{
    m_windowLevelLUTFilter->clearTransferFunction();
    m_hasTransferFunction = false;
}

vtkAlgorithm* ImagePipeline::getVtkAlgorithm() const
{
    return m_outputFilter;
}

void ImagePipeline::rebuild()
{
    if (m_phaseFilter->getNumberOfPhases() > 1 && m_enableColorMapping)
    {
        m_phaseFilter->setInput(m_input);
        m_windowLevelLUTFilter->setInput(m_phaseFilter->getOutput());
        m_outputFilter->SetInputConnection(m_windowLevelLUTFilter->getOutput().getVtkAlgorithmOutput());
    }
    else if (m_phaseFilter->getNumberOfPhases() > 1)
    {
        m_phaseFilter->setInput(m_input);
        m_outputFilter->SetInputConnection(m_phaseFilter->getOutput().getVtkAlgorithmOutput());
    }
    else if (m_enableColorMapping)
    {
        m_windowLevelLUTFilter->setInput(m_input);
        m_outputFilter->SetInputConnection(m_windowLevelLUTFilter->getOutput().getVtkAlgorithmOutput());
    }
    else
    {
        m_outputFilter->SetInputData(m_input);
    }
}

}
