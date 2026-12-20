#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "main/btl/Encount.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/global/Global.hpp"
#include "main/status/StageAttribute.hpp"
#include "main/status/MenuStatusWork.hpp"

int fld::FieldCommandEncount::isExec()
{
    if (!status::g_StageAttribute.isEncount()) {
        return false;
    }
    if (btl::Encount::getSingleton()->enable_ == 0) {
        return false;
    }
    if (btl::Encount::getSingleton()->isEncounted()) {
        if (status::g_MenuStatusWork.kuchibueEncount_ == 1) {
            status::g_MenuStatusWork.kuchibueEncount_ = 0;
        }
        return true;
    }
    return false;
}

int fld::FieldCommandEncount::isEnd()
{
    return true;
}

void fld::FieldCommandEncount::exec()
{
    if (btl::Encount::getSingleton()->isEncounted()) {
        btl::Encount::getSingleton()->execField();
        int land = FieldPlayerManager::getSingleton().getLandType();
        status::g_StageAttribute.setBtlMapNameOnField(g_Global.getFieldType(), land);
    }
    CommandObjectDefineFieldSystem::setEncount();
}
