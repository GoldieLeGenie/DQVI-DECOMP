#pragma thumb on
#include "main/ceremony/CeremonySetting.hpp"

ceremony::CeremonySetting g_CeremonySetting;

void ceremony::CeremonySetting::initialize()
{
    staffrollIndex_ = 0;
    nextActMap_ = 1;
    nextActPosition_.set(0, 0, 0);
    endingEnd_ = 0;
}
