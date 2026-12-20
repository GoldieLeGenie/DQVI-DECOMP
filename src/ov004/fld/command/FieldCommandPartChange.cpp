#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/global/Global.hpp"

int fld::FieldCommandPartChange::isExec()
{
    return g_Global.shiftPartyMessage_;     // DQ VI: the part change flag is at 0x28
}

void fld::FieldCommandPartChange::exec()
{
    CommandObjectDefineFieldSystem::setPartChange();
}

int fld::FieldCommandPartChange::isEnd()
{
    return true;
}
