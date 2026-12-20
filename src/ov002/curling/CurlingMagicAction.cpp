#pragma thumb on
#include "ov002/curling/CurlingBehavior.hpp"

namespace curling {

CurlingMagicAction::CurlingMagicAction()
{
}

CurlingMagicAction::~CurlingMagicAction()
{
}

void CurlingMagicAction::exec(CurlingEntityData* data)
{
    data->pos_ = data_ov002_02139458.pos_;
    if (data_ov002_02139458.magicType2_ == data->uid_) {
        data->animation_ = data_ov002_02139458.magicLevel2_ - 1;
        data->active_ = 1;
    } else {
        data->active_ = 0;
    }
}

}
