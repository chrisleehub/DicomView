#include "transdifferencetooldata.h"
#include "q2dviewer.h"
#include "volume.h"
#include "logging.h"

namespace dview {

TransDifferenceToolData::TransDifferenceToolData()
 : ToolData(), m_inputVolume(0), m_differenceVolume(0)
{
}

TransDifferenceToolData::~TransDifferenceToolData()
{
}

void TransDifferenceToolData::setInputVolume(Volume *input)
{
    m_inputVolume = input;
    
    m_differenceVolume = 0;
    
    m_sliceTranslations = QVector<QPair<int, int> >(m_inputVolume->getDimensions()[2], QPair<int, int>(0, 0));
}

void TransDifferenceToolData::setDifferenceVolume(Volume *input)
{
    m_differenceVolume = input;
}
}
