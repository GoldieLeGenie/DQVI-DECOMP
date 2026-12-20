#pragma thumb on
#include "ov002/curling/CurlingBehavior.hpp"
#include "ov002/curling/CurlingCourseState.hpp"

namespace curling {

CurlingEraseAction::CurlingEraseAction()
{
}

CurlingEraseAction::~CurlingEraseAction()
{
}

void CurlingEraseAction::exec(CurlingEntityData* data)
{
    if (data->hitEntity_ >= 0) {
        data_ov002_021392c8.stoneErased_ = 1;
        data_ov002_021392c8.slope_ = dss::Fix32(0L);
    }
}

}
