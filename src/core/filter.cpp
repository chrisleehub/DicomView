#include "filter.h"

#include "filteroutput.h"

#include <vtkAlgorithm.h>

namespace dview {

Filter::~Filter()
{
}

void Filter::update()
{
    this->getVtkAlgorithm()->Update();
}

FilterOutput Filter::getOutput()
{
    return FilterOutput(this);
}

}
