#include "main/script/sys/PlacementParameter.hpp"

int (*PlacementParameter::startFunction_)(void*);

THUMB PlacementParameter::PlacementParameter()
{
}

THUMB PlacementParameter::~PlacementParameter()
{
}

THUMB void PlacementParameter::setup(void* addr)
{
    dataObject_.setup(addr);
}

THUMB void PlacementParameter::cleanup()
{
    dataObject_.cleanup();
}

THUMB int PlacementParameter::execute()
{
    return startFunction_(dataObject_.getAddr());
}

THUMB void PlacementParameter::setStartFunction(int (*fc)(void*))
{
    startFunction_ = fc;
}
