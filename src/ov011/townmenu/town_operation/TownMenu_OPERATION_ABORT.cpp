#pragma ipa file
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_ABORT.hpp"
#include "ov019/townmenu/town_operation/TownMenu_OPERATION_ROOT.hpp"
#include "ov019/townmenu/TownMenuPlayerControl.hpp"
#include "ov019/townmenu/TownMenu_ROOT.hpp"
#include "ov001/town/TownStageManager.hpp"
#include "ov004/fld/FieldStage.hpp"
#include "main/cmn/CommonParticleEmitter.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/GameManager.hpp"
#include "main/menu/TownMenu_MESSAGE.hpp"
#include "main/object/BillboardCharacter.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/status/MenuStatusWork.hpp"
#include "main/util/PartUtility.hpp"

#pragma thumb on

using menu::TownMenuPlayerControl;

// DQ VI FieldStage: the pause flag of the field data
struct FieldStagePauseView {
    char unused_0000[0x5f8c];
    int pause_;                                 // 0x5F8C
};

inline void cmn::CommonParticleEmitter::pause(bool flag)
{
    stop_ = flag;
}

inline void fld::FieldStage::pause(int flag)
{
    ((FieldStagePauseView*)this)->pause_ = flag;
    cmn::CommonParticleEmitter::getSingleton()->pause(flag);
}

inline void TownMenu_OPERATION_ABORT::menuDraw()
{
}

inline void TownMenu_OPERATION_ABORT::menuExecute()
{
}

void TownMenu_OPERATION_ABORT::menuSetup()
{
    enableAbort_ = 0;
    gTownMenu_MESSAGE.openMessageForMENU();
    if (!cmn::g_cmnPartyInfo.isAbortSaveDungeon()) {
        gTownMenu_MESSAGE.addMessage(0xcb9ea, 0xcb9ec);
    } else if (!cmn::g_cmnPartyInfo.isAbortSaveTown()) {
        gTownMenu_MESSAGE.addMessage(0xcb9ee, 0xcb9f0, 0xcb9f2);
    } else {
        gTownMenu_MESSAGE.addMessage(0xcb9de);
        gTownMenu_MESSAGE.setYesNo();
        gTownMenu_MESSAGE.setYesNoSuperCancel(false);
        enableAbort_ = 1;
    }
}

void TownMenu_OPERATION_ABORT::menuUpdate()
{
    if (gTownMenu_MESSAGE.isOpen() == true) {
        int stat = gTownMenu_MESSAGE.stat_;
        if (stat == MENUBASE_STAT_OK) {
            if (enableAbort_ == 1) {
                status::g_MenuStatusWork.bookingFlag_ = 0xc;
                gTownMenu_MESSAGE.close();
                close();
                gTownMenu_ROOT.stat_ = MENUBASE_STAT_OK;
                if (utl::PartUtility::isTownPart() == true) {
                    twn::TownStageManager::getSingleton()->pause(1);
                    BillboardCharacter::setAllCharaAnim(false);
                } else if (utl::PartUtility::isFieldPart() == true) {
                    fld::FieldStage::getSingleton()->pause(1);
                    SpriteCharacter::setAllCharaAnim(0);
                }
                cmn::GameManager::getSingleton().playerManager_->setLock(true);
                return;
            }
            cancel();
        } else if (stat == MENUBASE_STAT_CANCEL) {
            cancel();
        }
    }
}

void TownMenu_OPERATION_ABORT::cancel()
{
    gTownMenu_MESSAGE.close();
    TownMenuPlayerControl::getSingleton()->activeTactics_ = TownMenu_OPERATION_ROOT::OP_ABORT;
    close();
    gTownMenu_OPERATION_ROOT.open();
}
