#pragma thumb on
#include "ov002/curling/CurlingBehavior.hpp"
#include "main/sound/SoundManager.hpp"

namespace curling {

CurlingCliffAction::CurlingCliffAction()
{
}

CurlingCliffAction::~CurlingCliffAction()
{
}

void CurlingCliffAction::exec(CurlingEntityData* data)
{
    if (data->hitEntity_ < 0) {
        return;
    }
    if (data->uid_ == 0x753a) {
        data_ov002_02139458.animation_ = 3;
    } else if (data->uid_ == 0x753b) {
        data_ov002_02139458.animation_ = 4;
    } else {
        data_ov002_02139458.animation_ = 5;
    }
    data_ov002_02139458.active_ = 0;
    data->collType_ = 0;
    data_ov002_02139458.setMomentumScalar(dss::Fix32(0L));
    data_ov002_02139458.magicType_ = 0;
    data_ov002_02139458.resultType_ = 3;
    SoundManager::playSe(0x163, 0);
}

}
