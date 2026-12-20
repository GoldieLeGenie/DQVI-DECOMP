#pragma thumb on
#include "ov004/fld/FieldCommand.hpp"
#include "main/cmn/ActionBase.hpp"
#include "main/cmn/BasicMapLink.hpp"
#include "main/cmn/CommandObjectField.hpp"
#include "main/cmn/PlayerManager.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"

int fld::FieldCommandPlayer::isExec()
{
    FieldPlayerManager& manager = FieldPlayerManager::getSingleton();
    manager.getPlayer().update();
    switch (manager.getPlayer().getMoveType()) {
    case 0:
    case 1:
        if (cmn::g_BasicMapLink.fieldPlayerMoveLink() == 1) {
            cmn::PlayerManager::setLock(true);
        }
        break;
    }
    return cmn::ActionBase::padInput_;
}

void fld::FieldCommandPlayer::exec()
{
    CommandObjectDefineFieldSystem::setPlayer();
}

int fld::FieldCommandPlayer::isEnd()
{
    return true;
}
