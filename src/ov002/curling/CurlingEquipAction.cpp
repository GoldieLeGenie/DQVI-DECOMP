#pragma thumb on
#include "ov002/curling/CurlingBehavior.hpp"

namespace curling {

CurlingEquipAction::CurlingEquipAction()
{
}

CurlingEquipAction::~CurlingEquipAction()
{
}

void CurlingEquipAction::exec(CurlingEntityData* data)
{
    data->pos_ = data_ov002_02139458.pos_;
    if (data_ov002_02139458.magicType_ == data->uid_) {
        data->active_ = 1;
    } else {
        data->active_ = 0;
    }
}

}
