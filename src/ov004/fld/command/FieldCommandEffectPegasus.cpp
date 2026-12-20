#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"

int fld::FieldCommandEffectPegasus::isExec()
{
    return false;
}

int fld::FieldCommandEffectPegasus::isEnd()
{
    return true;
}

void fld::FieldCommandEffectPegasus::exec()
{
    CommandObjectDefineFieldSystem::setEffectPegasus();
}
