#pragma ipa file
#include "main/script/CmdSetMermaidCharacter.hpp"
#include "main/script/ScriptSleepOffset.hpp"
#include "main/cmn/CommonPartyInfo.hpp"
#include "main/cmn/PartyMoveAction.hpp"
#include "main/object/DisplayCharacter.hpp"
#include "main/object/SpriteCharacter.hpp"
#include "main/status/PartyStatus.hpp"
#include "main/util/PartUtility.hpp"
#include "ov001/town/TownCharacterManager.hpp"
#include "ov001/town/TownPlayerManager.hpp"
#include "ov001/town/TownVehicleManager.hpp"
#include "ov001/town/character/TownCharacterBase.hpp"
#include "ov004/fld/FieldCharacterManager.hpp"
#include "ov004/fld/FieldPlayer.hpp"
#include "ov004/fld/FieldPlayerManager.hpp"
#include "ov004/fld/FieldVehicleManager.hpp"
#include "ov004/fld/FieldPlayerInfo.hpp"

#pragma thumb on

struct PARAM_SET_CHARACTER_ACTION {
    unsigned int type;                  // 0: sleep, 1-3: wriggle/animation, 4: lock the rotation, 5: near
    unsigned int flag;
};

struct PARAM_SET_PARTY_FRAME {
    unsigned int type;                  // 0: town, 1: field
    unsigned int frame;
};



inline ScriptCommand::ScriptCommand()
{
}

inline ScriptCommand::~ScriptCommand()
{
}

inline status::HaveStatusInfo& status::CharacterStatus::getHaveStatusInfo()
{
    return haveStatusInfo_;
}

inline int status::HaveStatus::getPlayerIndex() const
{
    return playerIndex_;
}

inline int status::HaveStatusInfo::getPlayerIndex() const
{
    return haveStatus_.getPlayerIndex();
}

inline void CmdSetMermaidCharacter::terminate()
{
}

inline twn::TownCharacterBase& TownCharacterManager::getCharacterData(int index)
{
    return *(twn::TownCharacterBase*)((char*)this + 4 + index * 0x108);
}

inline fld::FieldCharacterObject* fld::FieldCharacterManager::getCharacter(int ctrl)
{
    return character_[ctrl];
}

inline cmn::PartyMoveAction& getTownPartyMove(twn::TownPlayerManager& manager)
{
    return *(cmn::PartyMoveAction*)((char*)&manager + 0x1A34);
}

inline cmn::PartyMoveAction& getFieldPartyMove(fld::FieldPlayerManager& manager)
{
    return *(cmn::PartyMoveAction*)((char*)&manager + 0x230);
}

// Never called: the linker drops it with its table. Its 8-byte table only takes part in the ipa ordering of the six
// sleep Fix32 (with it the .data order matches the ROM).
inline int* CmdSetMermaidCharacter_unused()
{
    static int s_unused[2] = {1, 2};
    return s_unused;
}

int* CmdSetMermaidCharacter_unused2()
{
    return CmdSetMermaidCharacter_unused();
}

// DQ VI (iOS cmdSetCharacterAction)
bool cmdSetCharacterAction(void* scriptParam)
{
    PARAM_SET_CHARACTER_ACTION* param = (PARAM_SET_CHARACTER_ACTION*)scriptParam;
    int ctrl = getPlacementCtrlId();
    TownCharacterManager* manager = TownCharacterManager::getSingleton();
    switch (param->type) {
    case 0:
        manager->setSleepCharacter(ctrl, param->flag);
        break;
    case 1:
        manager->setWriggleCharacter(ctrl, 0);
        manager->setAnimation(ctrl, 1);
        break;
    case 2:
        manager->setAnimation(ctrl, 1);
        manager->setWriggleCharacter(ctrl, 1);
        break;
    case 3:
        manager->setWriggleCharacter(ctrl, 0);
        manager->setAnimation(ctrl, 0);
        break;
    case 4:
        manager->getCharacterData(ctrl).setLockRot(param->flag);
        break;
    case 5:
        manager->setNearCharacter(ctrl, param->flag);
        break;
    }
    return true;
}

void CmdSetMermaidCharacter::initialize(char* scriptParam)
{
    mermaid_ = false;
    status::g_Party.setDisplayMode();
    int count = status::g_Party.getCount();
    int last = count - 1;
    int ctrl = getPlacementCtrlId();
    moveType_ = -1;
    fade_ = false;
    for (int i = 0; i < count; i++) {
        if (status::g_Party.getPlayerStatus(last).getHaveStatusInfo().getPlayerIndex() == 0x10) {
            mermaid_ = true;
        }
    }
    if (utl::PartUtility::isTownPart()) {
        TownCharacterManager::getSingleton()->setDisplay(ctrl, false);
        TownCharacterManager::getSingleton()->setCollFlag(ctrl, false);
    } else if (utl::PartUtility::isFieldPart()) {
        fld::FieldCharacterManager::getSingleton()->getCharacter(ctrl)->setVisible(false);
    }
    if (mermaid_ == true) {
        dss::Fix32Vector3 pos;
        if (utl::PartUtility::isTownPart()) {
            pos = twn::TownVehicleManager::getSingleton()->vehicle_.getPosition();
            TownCharacterManager::getSingleton()->setPosition(ctrl, pos);
            TownCharacterManager::getSingleton()->setCollFlag(ctrl, false);
            if (cmn::g_cmnPartyInfo.rideOnType_ == 2) {
                moveType_ = 5;
                TownCharacterManager::getSingleton()->setDisplay(ctrl, true);
                TownCharacterManager::getSingleton()->setCollFlag(ctrl, false);
            } else {
                moveType_ = 0;
                TownCharacterManager::getSingleton()->setAlpha(ctrl, 0);
            }
        } else if (utl::PartUtility::isFieldPart()) {
            pos = fld::FieldVehicleManager::getSingleton()->vehicleBase().getPosition();
            fld::FieldCharacterManager::getSingleton()->getCharacter(ctrl)->setVisible(true);
            fld::FieldCharacterManager::getSingleton()->setPosition(ctrl, pos);
            fld::FieldCharacterManager::getSingleton()->getCharacter(ctrl)->setShadow(false);
            if (cmn::g_cmnPartyInfo.rideOnType_ == 2) {
                moveType_ = 1;
                fld::FieldCharacterManager::getSingleton()->getCharacter(ctrl)->setVisible(true);
            } else {
                moveType_ = 0;
                fld::FieldCharacterManager::getSingleton()->getCharacter(ctrl)->setAlpha(false);
            }
        }
    }
}

void CmdSetMermaidCharacter::execute()
{
    if (mermaid_ == true) {
        if (utl::PartUtility::isTownPart()) {
            townExecute();
        } else if (utl::PartUtility::isFieldPart()) {
            fieldExecute();
        }
    }
}

void CmdSetMermaidCharacter::townExecute()
{
    int moveType = *(int*)((char*)&twn::TownPlayerManager::getSingleton() + 0x15E0);
    int ctrl = getPlacementCtrlId();
    switch (moveType) {
    case 0:
        if (moveType_ == 5) {
            fade_ = true;
        }
        if (fade_ == true && TownCharacterManager::getSingleton()->getCharacterData(ctrl).isEndFade() == true) {
            TownCharacterManager::getSingleton()->getCharacterData(ctrl).setFadeType(3, 20);
            fade_ = false;
        }
        break;
    case 5: {
        if (moveType_ == 0) {
            fade_ = true;
        }
        if (fade_ == true && TownCharacterManager::getSingleton()->getCharacterData(ctrl).isEndFade() == true) {
            TownCharacterManager::getSingleton()->getCharacterData(ctrl).setFadeType(1, 20);
            fade_ = false;
        }
        dss::Fix32Vector3 pos(getTownPartyMove(twn::TownPlayerManager::getSingleton()).getMemberPos(3));
        int dir = getTownPartyMove(twn::TownPlayerManager::getSingleton()).getMemberDir(3);
        TownCharacterManager::getSingleton()->setPosition(ctrl, pos);
        TownCharacterManager::getSingleton()->setRotate(ctrl, dir);
        break;
    }
    }
    moveType_ = moveType;
}

void CmdSetMermaidCharacter::fieldExecute()
{
    int moveType = ((fld::FieldPlayer*)((char*)&fld::FieldPlayerManager::getSingleton() + 0xA0))->getMoveType();
    int ctrl = getPlacementCtrlId();
    switch (moveType) {
    case 0:
        if (moveType_ == 1) {
            fade_ = true;
        }
        if (fade_ == true && fld::FieldCharacterManager::getSingleton()->getCharacter(ctrl)->isFadeEnd() == true) {
            fld::FieldCharacterManager::getSingleton()->getCharacter(ctrl)->setFadeOut(20);
            fade_ = false;
        }
        break;
    case 1:
        if (moveType_ == 0) {
            fade_ = true;
        }
        if (fade_ == true && fld::FieldCharacterManager::getSingleton()->getCharacter(ctrl)->isFadeEnd() == true) {
            fld::FieldCharacterManager::getSingleton()->getCharacter(ctrl)->setFadeIn(20);
            fade_ = false;
        }
        if (fld::g_FieldPlayerInfo.getOffShip_ == 0) {
            dss::Fix32Vector3 pos(getFieldPartyMove(fld::FieldPlayerManager::getSingleton()).getMemberPos(1));
            int dir = getFieldPartyMove(fld::FieldPlayerManager::getSingleton()).getMemberDir(1);
            if (pos.vy <= fld::FieldVehicleManager::getSingleton()->vehicleBase().getPosition().vy) {
                fld::FieldCharacterManager::getSingleton()->getCharacter(ctrl)->setDepth(4);
            } else {
                fld::FieldCharacterManager::getSingleton()->getCharacter(ctrl)->setDepth(7);
            }
            pos.vy.value += 0x5000;
            fld::FieldCharacterManager::getSingleton()->setPosition(ctrl, pos);
            fld::FieldCharacterManager::getSingleton()->setDir(ctrl, dir);
        }
        break;
    }
    moveType_ = moveType;
}

int CmdSetMermaidCharacter::isEnd()
{
    if (mermaid_ == false) {
        return true;
    }
    return false;
}

CmdSetMermaidCharacter gCmdSetMermaidCharacter;

// DQ VI party draw layouts (the header ones are still DQ V's): town at TownPlayerManager 0x98, field at
// FieldPlayerManager 0x26C
struct TownPartyDrawView {
    int vtable_;                                 // 0x0000
    char chara_[8][0x280];                      // 0x0004 DisplayCharacter
    char dataObjectAndCount_[0x84];                        // 0x1404
    int countReal_;                             // 0x1488
    char shadowExeEffectPosFlag_[0xC];                         // 0x148C
    short charaIndex_[8];                       // 0x1498
    void setCurrentFrame(int index, int frame) { ((DisplayCharacter*)chara_[index])->setCurrentFrame(frame); }
};

struct FieldPartyDrawView {
    char chara_[8][0xD8];                       // 0x000 SpriteCharacter
    char drawNoneAndCount_[8];                            // 0x6C0
    int countReal_;                             // 0x6C8
    char heightAndDepth_[0x24];                         // 0x6CC
    short charaIndex_[8];                       // 0x6F0
    void setFrame(int index, int frame) { ((SpriteCharacter*)chara_[index])->setFrame(frame); }
};

// DQ VI (iOS cmdSetPartyFrame): the party's animation frame (the character index test is always true)
bool cmdSetPartyFrame(void* scriptParam)
{
    PARAM_SET_PARTY_FRAME* param = (PARAM_SET_PARTY_FRAME*)scriptParam;
    switch (param->type) {
    case 0: {
        twn::TownPlayerManager& manager = twn::TownPlayerManager::getSingleton();
        int i = 0;
        int count = *(int*)((char*)&manager + 0x1520);
        if (count > 0) {
            TownPartyDrawView* draw = (TownPartyDrawView*)((char*)&manager + 0x98);
            for (; i < count; i++) {
                if (draw->charaIndex_[i] != 0x59 || draw->charaIndex_[i] != 0x12C) {
                    ((DisplayCharacter*)((char*)&manager + 0x9C + i * 0x280))->setCurrentFrame(param->frame);
                }
            }
        }
        break;
    }
    case 1: {
        fld::FieldPlayerManager& manager = fld::FieldPlayerManager::getSingleton();
        int i = 0;
        int count = *(int*)((char*)&manager + 0x934);
        if (count > 0) {
            FieldPartyDrawView* draw = (FieldPartyDrawView*)((char*)&manager + 0x26C);
            for (; i < count; i++) {
                if (draw->charaIndex_[i] != 0x59 || draw->charaIndex_[i] != 0x12C) {
                    ((SpriteCharacter*)((char*)&manager + 0x26C + i * 0xD8))->setFrame(param->frame);
                }
            }
        }
        break;
    }
    }
    return true;
}
