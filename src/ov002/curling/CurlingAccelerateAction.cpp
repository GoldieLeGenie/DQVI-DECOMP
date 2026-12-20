#pragma thumb on
#include "ov002/curling/CurlingBehavior.hpp"
#include "ov002/curling/CurlingEffectManager.hpp"

static const dss::Fix32 s_accelerate(0xa4);

namespace curling {

CurlingAccelerateAction::CurlingAccelerateAction()
{
}

CurlingAccelerateAction::~CurlingAccelerateAction()
{
}

void CurlingAccelerateAction::exec(CurlingEntityData* data)
{
    if (data->hitEntity_ >= 0) {
        data_ov002_02139458.addMomentumScalar(dss::Fix32(s_accelerate));
        CurlingEffectManager::getSingleton()->setup(0x358, data->getPos(), false);
    }
}

}
