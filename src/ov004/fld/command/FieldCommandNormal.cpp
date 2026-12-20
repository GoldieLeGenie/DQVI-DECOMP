#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/status/MenuStatusWork.hpp"

int fld::FieldCommandNormal::isExec()
{
    status::g_MenuStatusWork.clearList();
    status::g_MenuStatusWork.menuEventMagic_ = 0;
    return true;
}

void fld::FieldCommandNormal::exec()
{
    CommandObjectDefineFieldSystem::setNormal();
}

int fld::FieldCommandNormal::isEnd()
{
    return true;
}
