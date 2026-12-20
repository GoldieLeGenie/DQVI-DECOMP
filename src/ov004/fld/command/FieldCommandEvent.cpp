#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "ov004/fld/FieldSystem.hpp"
#include "main/cmn/CommandObjectField.hpp"

inline fld::FieldSystemScript& fld::FieldSystem::getScriptSystem()
{
    return *(FieldSystemScript*)((char*)this + 0x79C);
}

int fld::FieldCommandEvent::isExec()
{
    return FieldSystem::getSingleton()->getScriptSystem().isEventLock();
}

void fld::FieldCommandEvent::exec()
{
    CommandObjectDefineFieldSystem::setScriptEvent();
}

int fld::FieldCommandEvent::isEnd()
{
    return true;
}
