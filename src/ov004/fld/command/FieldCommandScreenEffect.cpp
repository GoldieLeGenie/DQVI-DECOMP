#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/window/ScreenEffectManager.hpp"

int fld::FieldCommandScreenEffect::isExec()
{
    if (window::gScreenEffect.setupFlag_ != 0) {
        return true;
    }
    return false;
}

int fld::FieldCommandScreenEffect::isEnd()
{
    if (window::gScreenEffect.isEnd()) {
        window::gScreenEffect.cleanUp();
        return true;
    }
    return false;
}

void fld::FieldCommandScreenEffect::exec()
{
    CommandObjectDefineFieldSystem::setScreenEffect();
}
